"""
AI Agent phat trien AUTOSAR Classic R25-11 MCAL cho STM32F407VG (Phien ban SIEU TIET KIEM TOKEN).

Tinh nang toi uu token:
1. Quan ly trang thai ben vung trong ai_agent/state/project_state.json -> khong lam lai module da DONE.
2. Bo prompt chuan cho tung module MCAL trong thu muc prompts/ -> goi nhanh bang lenh: /run port, /run dio, /run mcu...
3. Moi lenh /run <module> tu dong reset lich su chat ve 0 token cu + nap dung 15 dong trang thai du an.
4. Ho tro tool_write_files_batch -> ghi nhieu file trong 1 luot goi API (giam 70-80% request & token).
5. Cache ket qua tool trong phien -> tranh tra cuu trung lap cung 1 thanh ghi/file nhieu lan.
6. Hien thi thong ke token thuc te sau moi luot + tu dong chong loi 429 Free Tier.
"""

from __future__ import annotations

import json
import math
import os
import re
import subprocess
import sys
import time
from pathlib import Path

from dotenv import load_dotenv
from google import genai
from google.genai import types

AGENT_TOOLS_DIR = Path(__file__).resolve().parent
AGENT_ROOT = AGENT_TOOLS_DIR.parent
PROJECT_ROOT = AGENT_ROOT.parent
FIRMWARE_ROOT = PROJECT_ROOT / "STM32F407VG"
PROMPTS_DIR = AGENT_ROOT / "prompts"
STATE_FILE = AGENT_ROOT / "state" / "project_state.json"

if str(AGENT_TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(AGENT_TOOLS_DIR))

from doc_search import read_rm0090_page, search_rm0090
from svd_lookup import SVDDatabase

_SVD_DB: SVDDatabase | None = None
_AUTOSAR_CACHE: dict | None = None
_SESSION_TOOL_CACHE: dict[str, str] = {}
AUTOSAR_INDEX_FILE = AGENT_ROOT / "docs" / "autosar" / "autosar_index.json"

MIN_SECONDS_BETWEEN_API_CALLS = 4.5
_LAST_API_CALL_TS = 0.0
MAX_TOOL_OUTPUT_CHARS = 4500


def _get_svd() -> SVDDatabase:
    global _SVD_DB
    if _SVD_DB is None:
        _SVD_DB = SVDDatabase()
    return _SVD_DB


def _get_autosar_index() -> dict | None:
    global _AUTOSAR_CACHE
    if _AUTOSAR_CACHE is None and AUTOSAR_INDEX_FILE.exists():
        _AUTOSAR_CACHE = json.loads(AUTOSAR_INDEX_FILE.read_text(encoding="utf-8"))
    return _AUTOSAR_CACHE


def _load_project_state() -> dict:
    if STATE_FILE.exists():
        return json.loads(STATE_FILE.read_text(encoding="utf-8"))
    return {"target_mcu": "STM32F407VGT6", "autosar_release": "R25-11 (4.11.0)", "modules": {}}


def _save_project_state(state: dict) -> None:
    STATE_FILE.parent.mkdir(parents=True, exist_ok=True)
    STATE_FILE.write_text(json.dumps(state, indent=2, ensure_ascii=False), encoding="utf-8")


def _format_state_summary() -> str:
    state = _load_project_state()
    mods = state.get("modules", {})
    if not mods:
        return "Chua co module nao danh dau DONE."
    lines = ["TRANG THAI DU AN HIEN TAI (KHONG viet lai cac module DONE):"]
    for name, info in mods.items():
        status = info.get("status", "UNKNOWN")
        files = ", ".join(info.get("files", []))
        lines.append(f"- {name}: [{status}] ({files})")
    return "\n".join(lines)


def _safe_project_path(rel_path: str) -> Path:
    target = (PROJECT_ROOT / rel_path).resolve()
    if not str(target).startswith(str(PROJECT_ROOT.resolve())):
        raise ValueError("Duong dan khong hop le: khong duoc truy cap ngoai thu muc du an.")
    return target


def _trim(text: str, limit: int = MAX_TOOL_OUTPUT_CHARS) -> str:
    if len(text) <= limit:
        return text
    return text[:limit] + f"\n... [Rut gon de tiet kiem token, tong {len(text)} ky tu]"


def _validate_writable(rel_path: str) -> tuple[bool, str]:
    norm = rel_path.replace("\\", "/").lstrip("./")
    allowed_roots = ("STM32F407VG/App/", "STM32F407VG/RTE/", "STM32F407VG/BSW/", "STM32F407VG/MCAL/", "STM32F407VG/Config/", "STM32F407VG/Common/", "STM32F407VG/Platform/")
    if not norm.startswith(allowed_roots):
        return False, f"Tu choi '{norm}': chi duoc ghi file .c/.h trong STM32F407VG/ (App, RTE, BSW, MCAL, Config, Common, Platform)."
    if not (norm.endswith(".c") or norm.endswith(".h")):
        return False, f"Tu choi '{norm}': chi duoc ghi file .c va .h."
    return True, norm


# =====================================================================
# BO CONG CU (TOOLS) TOI UU TOKEN
# =====================================================================

def tool_list_project_files(rel_dir: str = ".") -> str:
    """Liet ke cay file trong thu muc (vd: 'Refer_STM32F407VG', 'Mcal', 'Core')."""
    cache_key = f"list:{rel_dir}"
    if cache_key in _SESSION_TOOL_CACHE:
        return "[Cache] Da liet ke thu muc nay o buoc truoc, hay dung lai ket qua tren."
    print(f"  [Tool] list_project_files({rel_dir!r})")
    try:
        base = _safe_project_path(rel_dir)
        if not base.exists():
            return f"Thu muc khong ton tai: {rel_dir}"
        ignore = {".git", ".venv", "build", "out", "__pycache__", "rm0090_md", "autosar"}
        items = []
        for root, dirs, files in os.walk(base):
            dirs[:] = sorted([d for d in dirs if d not in ignore])
            for fname in sorted(files):
                items.append(Path(root, fname).relative_to(PROJECT_ROOT).as_posix())
                if len(items) >= 120:
                    items.append("... (gioi han 120 file)")
                    res = "\n".join(items)
                    _SESSION_TOOL_CACHE[cache_key] = res
                    return res
        res = "\n".join(items) if items else f"Thu muc '{rel_dir}' dang trong."
        _SESSION_TOOL_CACHE[cache_key] = res
        return res
    except Exception as e:
        return f"Loi liet ke thu muc: {e}"


def tool_read_project_file(rel_path: str) -> str:
    """Doc noi dung 1 file trong du an (Refer_STM32F407VG, Mcal, Core)."""
    print(f"  [Tool] read_project_file({rel_path!r})")
    try:
        p = _safe_project_path(rel_path)
        if not p.exists():
            return f"File khong ton tai: {rel_path}"
        return _trim(p.read_text(encoding="utf-8", errors="replace"), 6000)
    except Exception as e:
        return f"Loi doc file: {e}"


def tool_write_project_file(rel_path: str, content: str) -> str:
    """Ghi 1 file .c / .h trong Core/ hoac Mcal/. Nen uu tien tool_write_files_batch khi ghi nhieu file."""
    print(f"  [Tool] write_project_file({rel_path!r}, {len(content)} chars)")
    ok, msg = _validate_writable(rel_path)
    if not ok:
        return msg
    try:
        p = _safe_project_path(msg)
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(content, encoding="utf-8", newline="\n")
        _SESSION_TOOL_CACHE.clear()
        return f"Da ghi thanh cong: {msg}"
    except Exception as e:
        return f"Loi ghi file: {e}"


def tool_write_files_batch(files_json: str) -> str:
    """Ghi NHIEU file .c / .h trong Core/ hoac Mcal/ chi trong 1 luot goi tool de tiet kiem token.
    files_json la chuoi JSON object dang: {"Mcal/Dio/include/Dio.h": "...", "Mcal/Dio/src/Dio.c": "..."}
    """
    print("  [Tool] write_files_batch(...)")
    try:
        mapping = json.loads(files_json)
        if not isinstance(mapping, dict):
            return "Loi: files_json phai la JSON object {duong_dan: noi_dung}."
    except Exception as e:
        return f"Loi parse JSON trong files_json: {e}"

    results = []
    for rel_path, content in mapping.items():
        ok, msg = _validate_writable(str(rel_path))
        if not ok:
            results.append(f"SKIP {msg}")
            continue
        try:
            p = _safe_project_path(msg)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(str(content), encoding="utf-8", newline="\n")
            print(f"    -> Wrote {msg} ({len(str(content))} chars)")
            results.append(f"OK: {msg}")
        except Exception as e:
            results.append(f"ERR {msg}: {e}")
    _SESSION_TOOL_CACHE.clear()
    return "\n".join(results)


def tool_list_registers(peripheral: str) -> str:
    """Liet ke thanh ghi cua 1 ngoai vi STM32F407 tu SVD."""
    cache_key = f"regs:{peripheral.upper()}"
    if cache_key in _SESSION_TOOL_CACHE:
        return f"[Cache] Da liet ke thanh ghi {peripheral} o buoc truoc."
    print(f"  [Tool] list_registers({peripheral})")
    res = _trim(_get_svd().list_registers(peripheral))
    _SESSION_TOOL_CACHE[cache_key] = res
    return res


def tool_lookup_register(peripheral: str, register: str) -> str:
    """Tra cuu dia chi thuc, offset va bitfield cua thanh ghi tu STM32F407.svd."""
    cache_key = f"reg:{peripheral.upper()}.{register.upper()}"
    if cache_key in _SESSION_TOOL_CACHE:
        return f"[Cache] Da tra cuu {peripheral}.{register} o buoc truoc, hay dung lai ket qua tren."
    print(f"  [Tool] lookup_register({peripheral}, {register})")
    res = _trim(_get_svd().lookup_register(peripheral, register), 3500)
    _SESSION_TOOL_CACHE[cache_key] = res
    return res


def tool_search_rm0090(query: str, top_k: int = 3) -> str:
    """Tim kiem thong tin phan cung STM32F407 trong RM0090."""
    print(f"  [Tool] search_rm0090({query!r}, top_k={top_k})")
    return _trim(search_rm0090(query, top_k=min(max(top_k, 1), 4)), 3500)


def tool_read_rm0090_page(page_num: int) -> str:
    """Doc 1 trang cu the trong RM0090."""
    print(f"  [Tool] read_rm0090_page({page_num})")
    return _trim(read_rm0090_page(page_num), 4000)


def tool_list_autosar_docs() -> str:
    """Liet ke cac file PDF AUTOSAR R25-11 da danh chi muc."""
    print("  [Tool] list_autosar_docs()")
    data = _get_autosar_index()
    if not data:
        return "Chua co chi muc AUTOSAR. Hay chay python ai_agent/src/autosar_indexer.py."
    return "\n".join(f"- {d['name']} ({d['pages']}p)" for d in data.get("docs", []))


def tool_search_autosar(query: str, doc_filter: str = "", top_k: int = 3) -> str:
    """Tim kiem yeu cau chuan AUTOSAR R25-11 (loc theo module qua doc_filter, vd: 'Port', 'DIO', 'MCU')."""
    print(f"  [Tool] search_autosar({query!r}, doc_filter={doc_filter!r}, top_k={top_k})")
    data = _get_autosar_index()
    if not data:
        return "Chua co chi muc PDF AUTOSAR."
    pages = data.get("pages", [])
    if doc_filter:
        f_low = doc_filter.lower()
        pages = [p for p in pages if f_low in p["doc"].lower() or f_low in p.get("rel_path", "").lower()]
        if not pages:
            return f"Khong co tai lieu AUTOSAR nao khop doc_filter='{doc_filter}'."

    tokens = set(re.findall(r"[a-z0-9_]+", query.lower()))
    if not tokens:
        return "Tu khoa trong."
    patterns = {t: re.compile(rf"\b{re.escape(t)}\b") for t in tokens}
    total = max(len(pages), 1)
    df = {t: sum(1 for p in pages if patterns[t].search(p["text"].lower())) for t in tokens}

    scored = []
    phrase = query.lower().strip()
    for p in pages:
        low = p["text"].lower()
        score = 0.0
        matched = 0
        for t in tokens:
            cnt = len(patterns[t].findall(low))
            if cnt:
                matched += 1
                score += (1.0 + math.log(cnt)) * (math.log((total + 1) / (df[t] + 1)) + 1.0)
        if score == 0:
            continue
        if phrase in low:
            score *= 1.6
        score *= (0.4 + 0.6 * (matched / len(tokens)))
        head = low[:250]
        if "table of contents" in head or "document change history" in head or low.count(".....") > 5:
            score *= 0.15
        scored.append((score, p["doc"], p["page"], p["text"], low))

    if not scored:
        return f"Khong tim thay '{query}' trong AUTOSAR R25-11."

    scored.sort(key=lambda x: x[0], reverse=True)
    out = [f"Ket qua AUTOSAR R25-11 cho '{query}':"]
    for score, doc, page, text, low in scored[:min(max(top_k, 1), 4)]:
        rarest = min(tokens, key=lambda t: df[t] if df[t] > 0 else 10**9)
        m = patterns[rarest].search(low)
        pos = m.start() if m else 0
        start = max(0, pos - 140)
        snippet = text[start:start + 550].replace("\n", " ")
        out.append(f"\n[{doc} - p.{page}]\n...{snippet}...")
    return _trim("\n".join(out), 3500)


def tool_read_autosar_page(doc_name: str, page_num: int) -> str:
    """Doc 1 trang cu the trong PDF AUTOSAR R25-11."""
    print(f"  [Tool] read_autosar_page({doc_name!r}, {page_num})")
    data = _get_autosar_index()
    if not data:
        return "Chua co chi muc AUTOSAR."
    d_low = doc_name.lower()
    for p in data.get("pages", []):
        if d_low in p["doc"].lower() and p["page"] == page_num:
            return _trim(f"=== {p['doc']} - p.{page_num} ===\n{p['text']}", 4000)
    return f"Khong tim thay trang {page_num} trong '{doc_name}'."


def tool_build_firmware() -> str:
    """Bien dich firmware STM32F407 (Core/ + Mcal/) bang CMake + Ninja."""
    print("  [Tool] build_firmware() -> cmake --build build")
    try:
        subprocess.run(
            ["cmake", "-S", "STM32F407VG/Build", "-B", "STM32F407VG/Build/out", "-G", "Ninja", "-DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake", "-DCMAKE_BUILD_TYPE=Debug"],
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            timeout=60,
        )
        res = subprocess.run(
            ["cmake", "--build", "STM32F407VG/Build/out"],
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            timeout=60,
        )
        output = (res.stdout + "\n" + res.stderr).strip()
        if res.returncode == 0:
            return f"BUILD THANH CONG!\n{output[-1200:]}"
        return f"BUILD THAT BAI (exit code {res.returncode}):\n{output[-2200:]}"
    except Exception as e:
        return f"Loi build: {e}"


TOOL_MAP = {
    "tool_list_project_files": tool_list_project_files,
    "tool_read_project_file": tool_read_project_file,
    "tool_write_project_file": tool_write_project_file,
    "tool_write_files_batch": tool_write_files_batch,
    "tool_list_registers": tool_list_registers,
    "tool_lookup_register": tool_lookup_register,
    "tool_search_rm0090": tool_search_rm0090,
    "tool_read_rm0090_page": tool_read_rm0090_page,
    "tool_list_autosar_docs": tool_list_autosar_docs,
    "tool_search_autosar": tool_search_autosar,
    "tool_read_autosar_page": tool_read_autosar_page,
    "tool_build_firmware": tool_build_firmware,
}


def _call_with_retry(fn, *args, max_retries: int = 4, **kwargs):
    global _LAST_API_CALL_TS
    for attempt in range(max_retries):
        elapsed = time.time() - _LAST_API_CALL_TS
        if elapsed < MIN_SECONDS_BETWEEN_API_CALLS:
            time.sleep(MIN_SECONDS_BETWEEN_API_CALLS - elapsed)
        try:
            _LAST_API_CALL_TS = time.time()
            return fn(*args, **kwargs)
        except Exception as e:
            msg = str(e)
            if any(k in msg for k in ("429", "RESOURCE_EXHAUSTED", "503", "UNAVAILABLE")):
                m = re.search(r"retry in (\d+(?:\.\d+)?)s", msg, re.IGNORECASE)
                wait_sec = int(float(m.group(1))) + 3 if m else 35
                wait_sec = 10 if ("503" in msg or "UNAVAILABLE" in msg) else wait_sec
                print(f"  [Retry 429/503] Tam nghi {wait_sec}s roi tu dong chay tiep ({attempt + 1}/{max_retries})...")
                time.sleep(wait_sec)
                continue
            raise
    raise RuntimeError("Vuot qua so lan thu lai do Rate Limit 429.")


def load_system_prompt() -> str:
    agents_file = AGENT_ROOT / "AGENTS.md"
    base = agents_file.read_text(encoding="utf-8") if agents_file.exists() else ""
    return (
        base
        + "\n\n## QUY TAC TIET KIEM TOKEN\n"
        + "- Uu tien dung `tool_write_files_batch` de ghi gop nhieu file cung luc thay vi ghi le tung file.\n"
        + "- KHONG doc lai hoac viet lai cac module da o trang thai DONE ben duoi.\n\n"
        + _format_state_summary()
    )


def find_prompt_file(module_key: str) -> Path | None:
    if not PROMPTS_DIR.exists():
        return None
    key = module_key.lower().strip()
    for p in sorted(PROMPTS_DIR.glob("*.md")):
        if p.name.startswith("_"):
            continue
        stem = p.stem.lower()
        if stem == key or stem.endswith(f"_{key}") or key in stem:
            return p
    return None


def list_prompts() -> None:
    if not PROMPTS_DIR.exists():
        print("Chua co thu muc prompts/.")
        return
    print("Danh sach prompt chuan MCAL R25-11 (chay bang lenh: /run <ten>):")
    for p in sorted(PROMPTS_DIR.glob("*.md")):
        if p.name.startswith("_"):
            continue
        short = re.sub(r"^\d+_", "", p.stem)
        print(f"  - /run {short:8s}  ({p.name})")


def mark_module_done(module_name: str) -> None:
    mod_title = module_name.strip().capitalize()
    files = []
    for root_name in ("MCAL/HLD-MCAL", "MCAL/IPC_MCAL", "MCAL/IP_MCAL", "Config"):
        d = FIRMWARE_ROOT / root_name / mod_title
        if d.exists():
            files.extend(sorted(p.relative_to(PROJECT_ROOT).as_posix() for p in d.rglob("*") if p.is_file()))
    state = _load_project_state()
    state.setdefault("modules", {})[mod_title] = {
        "status": "DONE",
        "files": files,
        "note": "Da hoan thanh va build xanh. KHONG viet lai."
    }
    _save_project_state(state)
    print(f"-> Da khoa trang thai [{mod_title} = DONE] ({len(files)} file) vao ai_agent/state/project_state.json.")


def run_agent_turn(chat, user_msg: str, max_steps: int = 16) -> tuple[str, int, int]:
    total_in = 0
    total_out = 0
    response = _call_with_retry(chat.send_message, user_msg)

    for _ in range(max_steps):
        usage = getattr(response, "usage_metadata", None)
        if usage:
            total_in += getattr(usage, "prompt_token_count", 0) or 0
            total_out += getattr(usage, "candidates_token_count", 0) or 0

        func_calls = getattr(response, "function_calls", None) or []
        if not func_calls:
            return (response.text or "(Khong co phan hoi)"), total_in, total_out

        tool_parts = []
        for fc in func_calls:
            fn = TOOL_MAP.get(fc.name)
            if fn is None:
                result_str = f"Khong tim thay tool: {fc.name}"
            else:
                try:
                    kwargs = dict(fc.args) if fc.args else {}
                    result_str = str(fn(**kwargs))
                except Exception as e:
                    result_str = f"Loi khi goi {fc.name}: {e}"
            tool_parts.append(
                types.Part.from_function_response(name=fc.name, response={"result": result_str})
            )
        response = _call_with_retry(chat.send_message, tool_parts)

    return (response.text or "") + "\n[Canh bao: Dat gioi han buoc tool]", total_in, total_out


def main() -> None:
    load_dotenv(AGENT_ROOT / ".env")
    api_key = os.getenv("GEMINI_API_KEY", "").strip()
    model_name = os.getenv("GEMINI_MODEL", "gemini-3.5-flash-lite").strip()

    if not api_key or api_key == "dan_api_key_cua_ban_vao_day":
        print("LOI: Chua cau hinh GEMINI_API_KEY trong file .env!")
        sys.exit(1)

    client = genai.Client(api_key=api_key)

    def create_chat():
        _SESSION_TOOL_CACHE.clear()
        return client.chats.create(
            model=model_name,
            config=types.GenerateContentConfig(
                system_instruction=load_system_prompt(),
                tools=list(TOOL_MAP.values()),
                temperature=0.15,
                automatic_function_calling=types.AutomaticFunctionCallingConfig(disable=True),
            ),
        )

    chat = create_chat()

    print("=" * 74)
    print(f" STM32F407VG AUTOSAR R25-11 MCAL AGENT - CHE DO TIET KIEM TOKEN ({model_name})")
    print(" Lenh nhanh:")
    print("   /prompts       : Xem danh sach prompt chuan tung module MCAL")
    print("   /run <module>  : Reset lich su (0 token cu) & chay prompt chuan (vd: /run port)")
    print("   /done <module> : Khoa module da xong de cac lan sau khong lam lai (vd: /done port)")
    print("   /status        : Xem trang thai cac module da hoan thanh")
    print("   clear | exit   : Xoa lich su chat | Thoat")
    print("=" * 74)

    while True:
        try:
            user_msg = input("\nBan > ").strip()
        except (KeyboardInterrupt, EOFError):
            print("\nTam biet!")
            break

        if not user_msg:
            continue
        low = user_msg.lower()
        if low in {"exit", "quit", "q"}:
            print("Tam biet!")
            break
        if low == "clear":
            chat = create_chat()
            print("-> Da xoa lich su chat (0 token cu).")
            continue
        if low in {"/prompts", "prompts"}:
            list_prompts()
            continue
        if low in {"/status", "status"}:
            print(_format_state_summary())
            continue
        if low.startswith("/done ") or low.startswith("done "):
            mod = user_msg.split(maxsplit=1)[1]
            mark_module_done(mod)
            chat = create_chat()
            continue
        if low.startswith("/run ") or low.startswith("run "):
            mod = user_msg.split(maxsplit=1)[1].strip()
            pfile = find_prompt_file(mod)
            if not pfile:
                print(f"Khong tim thay prompt cho '{mod}'. Go /prompts de xem danh sach.")
                continue
            print(f"-> Reset lich su chat & nap prompt chuan: {pfile.name}")
            chat = create_chat()
            user_msg = pfile.read_text(encoding="utf-8")

        try:
            reply, tin, tout = run_agent_turn(chat, user_msg)
            print(f"\nAgent > {reply}")
            print(f"\n[Token luot nay] Input: {tin:,} | Output: {tout:,}")
        except Exception as e:
            print(f"\n[Loi goi Gemini API]: {e}")


if __name__ == "__main__":
    main()
