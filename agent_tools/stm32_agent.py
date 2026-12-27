"""
AI Agent lap trinh STM32F407VG: tu dong doc SVD + RM0090, viet/sua code C va bien dich CMake.

Cach chay:
    1. Copy .env.example thanh .env va dien GEMINI_API_KEY
    2. .venv\Scripts\activate
    3. python agent_tools/stm32_agent.py
"""

from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

from dotenv import load_dotenv
from google import genai
from google.genai import types

# Them thu muc agent_tools vao sys.path de import cac module cung thu muc
AGENT_TOOLS_DIR = Path(__file__).resolve().parent
PROJECT_ROOT = AGENT_TOOLS_DIR.parent
if str(AGENT_TOOLS_DIR) not in sys.path:
    sys.path.insert(0, str(AGENT_TOOLS_DIR))

from doc_search import read_rm0090_page, search_rm0090
from svd_lookup import SVDDatabase

# Khoi tao CSDL thanh ghi SVD 1 lan duy nhat de tra cuu tuc thoi
_SVD_DB: SVDDatabase | None = None


def _get_svd() -> SVDDatabase:
    global _SVD_DB
    if _SVD_DB is None:
        _SVD_DB = SVDDatabase()
    return _SVD_DB


def _safe_project_path(rel_path: str) -> Path:
    target = (PROJECT_ROOT / rel_path).resolve()
    if not str(target).startswith(str(PROJECT_ROOT.resolve())):
        raise ValueError("Duong dan khong hop le: khong duoc truy cap ngoai thu muc du an.")
    return target


# =====================================================================
# BO 7 CONG CU (TOOLS) CAP CHO AI AGENT
# =====================================================================

def tool_list_registers(peripheral: str) -> str:
    """Liet ke tat ca thanh ghi va dia chi cua mot ngoai vi STM32F407 (vd: RCC, GPIOD, USART2, TIM2, CAN1)."""
    print(f"  [Tool] list_registers({peripheral})")
    return _get_svd().list_registers(peripheral)


def tool_lookup_register(peripheral: str, register: str) -> str:
    """Tra cuu chi tiet dia chi thuc, offset va tat ca cac bitfield cua mot thanh ghi tu STM32F407.svd."""
    print(f"  [Tool] lookup_register({peripheral}, {register})")
    return _get_svd().lookup_register(peripheral, register)


def tool_search_rm0090(query: str, top_k: int = 4) -> str:
    """Tim kiem thong tin ky thuat, quy trinh cau hinh va cong thuc trong Reference Manual RM0090."""
    print(f"  [Tool] search_rm0090({query!r}, top_k={top_k})")
    return search_rm0090(query, top_k=min(max(top_k, 1), 8))


def tool_read_rm0090_page(page_num: int) -> str:
    """Doc nguyen noi dung mot trang cu the trong Reference Manual RM0090 theo so trang."""
    print(f"  [Tool] read_rm0090_page({page_num})")
    return read_rm0090_page(page_num)


def tool_read_project_file(rel_path: str) -> str:
    """Doc noi dung mot file trong du an (vd: Core/Src/main.c, CMakeLists.txt, STM32F407VGTx_FLASH.ld)."""
    print(f"  [Tool] read_project_file({rel_path!r})")
    try:
        p = _safe_project_path(rel_path)
        if not p.exists():
            return f"File khong ton tai: {rel_path}"
        return p.read_text(encoding="utf-8", errors="replace")
    except Exception as e:
        return f"Loi doc file: {e}"


def tool_write_project_file(rel_path: str, content: str) -> str:
    """Tao moi hoac ghi de file ma nguon trong thu muc Core/ (vd: Core/Src/main.c, Core/Inc/uart.h)."""
    print(f"  [Tool] write_project_file({rel_path!r}, {len(content)} chars)")
    norm = rel_path.replace("\\", "/").lstrip("./")
    if not (norm.startswith("Core/") or norm == "CMakeLists.txt"):
        return "Tu choi ghi file: Agent chi duoc phep tao/sua file trong thu muc Core/ hoac CMakeLists.txt."
    try:
        p = _safe_project_path(norm)
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(content, encoding="utf-8", newline="\n")
        return f"Da ghi thanh cong file: {norm}"
    except Exception as e:
        return f"Loi ghi file: {e}"


def tool_build_firmware() -> str:
    """Bien dich firmware STM32F407 bang CMake + Ninja va tra ve ket qua hoac loi compiler."""
    print("  [Tool] build_firmware() -> cmake --build build")
    try:
        res = subprocess.run(
            ["cmake", "--build", "build"],
            cwd=str(PROJECT_ROOT),
            capture_output=True,
            text=True,
            timeout=60,
        )
        output = (res.stdout + "\n" + res.stderr).strip()
        if res.returncode == 0:
            return f"BUILD THANH CONG!\n{output[-2000:]}"
        return f"BUILD THAT BAI (exit code {res.returncode}):\n{output[-3000:]}"
    except Exception as e:
        return f"Loi khi chay cmake --build build: {e}"


def load_system_prompt() -> str:
    agents_file = PROJECT_ROOT / "AGENTS.md"
    if agents_file.exists():
        return agents_file.read_text(encoding="utf-8")
    return "Ban la ky su nhung chuyen lap trinh STM32F407VG. Luon tra cuu SVD va RM0090 truoc khi viet code va build de kiem tra."


def main() -> None:
    load_dotenv(PROJECT_ROOT / ".env")
    api_key = os.getenv("GEMINI_API_KEY", "").strip()
    model_name = os.getenv("GEMINI_MODEL", "gemini-2.5-flash").strip()

    if not api_key or api_key == "dan_api_key_cua_ban_vao_day":
        print("LOI: Chua cau hinh GEMINI_API_KEY trong file .env!")
        print("Hay copy .env.example thanh .env va dien API key lay tai https://aistudio.google.com/apikey")
        sys.exit(1)

    client = genai.Client(api_key=api_key)

    tools = [
        tool_list_registers,
        tool_lookup_register,
        tool_search_rm0090,
        tool_read_rm0090_page,
        tool_read_project_file,
        tool_write_project_file,
        tool_build_firmware,
    ]

    chat = client.chats.create(
        model=model_name,
        config=types.GenerateContentConfig(
            system_instruction=load_system_prompt(),
            tools=tools,
            temperature=0.2,
            automatic_function_calling=types.AutomaticFunctionCallingConfig(
                maximum_remote_calls=15
            ),
        ),
    )

    print("=" * 65)
    print(f" STM32F407VG AI AGENT (Model: {model_name})")
    print(" Go yeu cau lap trinh hoac tra cuu tai lieu. Go 'exit' de thoat.")
    print("=" * 65)

    while True:
        try:
            user_msg = input("\nBan > ").strip()
        except (KeyboardInterrupt, EOFError):
            print("\nTam biet!")
            break

        if not user_msg:
            continue
        if user_msg.lower() in {"exit", "quit", "q"}:
            print("Tam biet!")
            break

        try:
            response = chat.send_message(user_msg)
            print(f"\nAgent > {response.text}")
        except Exception as e:
            print(f"\n[Loi goi Gemini API]: {e}")


if __name__ == "__main__":
    main()
