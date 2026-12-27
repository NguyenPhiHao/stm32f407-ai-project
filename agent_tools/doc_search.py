"""
Cong cu tim kiem nhanh trong Reference Manual RM0090 (da danh chi muc boi rm0090_indexer.py).
Co the dung qua CLI hoac import vao AI Agent.

Vi du CLI:
    python agent_tools/doc_search.py "bxCAN bit timing" --top 5
    python agent_tools/doc_search.py --page 1095
"""

from __future__ import annotations

import argparse
import json
import math
import re
from pathlib import Path

PROJECT_ROOT = Path(__file__).resolve().parent.parent
INDEX_FILE = PROJECT_ROOT / "docs" / "rm0090_md" / "index.json"


def _tokenize(text: str) -> list[str]:
    return re.findall(r"[a-z0-9_]+", text.lower())


def _load_index() -> dict:
    if not INDEX_FILE.exists():
        raise FileNotFoundError(
            f"Chua co chi muc {INDEX_FILE}. "
            "Hay chay: python agent_tools/rm0090_indexer.py truoc."
        )
    with INDEX_FILE.open("r", encoding="utf-8") as f:
        return json.load(f)


def read_rm0090_page(page_num: int) -> str:
    data = _load_index()
    pages = data["pages"]
    if page_num < 1 or page_num > len(pages):
        return f"Trang {page_num} khong hop le (tong so trang: {len(pages)})."
    return f"=== RM0090 - Trang {page_num} ===\n{pages[page_num - 1]['text']}"


def search_rm0090(query: str, top_k: int = 5, snippet_chars: int = 700) -> str:
    data = _load_index()
    pages = data["pages"]
    q_tokens = _tokenize(query)
    if not q_tokens:
        return "Tu khoa tim kiem trong."

    q_set = set(q_tokens)
    total_docs = len(pages)

    df: dict[str, int] = {t: 0 for t in q_set}
    doc_lower_list = []
    for p in pages:
        low = p["text"].lower()
        doc_lower_list.append(low)
        for t in q_set:
            if t in low:
                df[t] += 1

    scored = []
    phrase = query.lower().strip()
    for p, low in zip(pages, doc_lower_list):
        if not low:
            continue
        score = 0.0
        matched_terms = 0
        for t in q_set:
            count = low.count(t)
            if count > 0:
                matched_terms += 1
                idf = math.log((total_docs + 1) / (df[t] + 1)) + 1.0
                score += (1.0 + math.log(count)) * idf
        if phrase in low:
            score *= 1.5
        score *= (0.5 + 0.5 * (matched_terms / len(q_set)))
        if score > 0:
            scored.append((score, p["page"], p["text"], low))

    if not scored:
        return f"Khong tim thay ket qua nao trong RM0090 cho '{query}'."

    scored.sort(key=lambda x: x[0], reverse=True)
    results = [f"Ket qua tim kiem RM0090 cho '{query}' (Top {min(top_k, len(scored))}):"]

    for score, page_num, text, low in scored[:top_k]:
        rarest = min(q_set, key=lambda t: df[t] if df[t] > 0 else 10**9)
        pos = low.find(rarest)
        if pos == -1:
            pos = 0
        start = max(0, pos - 180)
        end = min(len(text), start + snippet_chars)
        snippet = text[start:end].replace("\n", " ")
        results.append(f"\n[Trang {page_num} | Diem: {score:.1f}]\n...{snippet}...")

    return "\n".join(results)


def main() -> None:
    parser = argparse.ArgumentParser(description="Tim kiem nhanh tai lieu RM0090 (STM32F407)")
    parser.add_argument("query", nargs="?", help="Tu khoa tim kiem (vd: 'CAN1 BTR bit timing')")
    parser.add_argument("--top", type=int, default=5, help="So ket qua tra ve (mac dinh 5)")
    parser.add_argument("--page", type=int, default=None, help="Doc nguyen 1 trang cu the")
    args = parser.parse_args()

    if args.page is not None:
        print(read_rm0090_page(args.page))
    elif args.query:
        print(search_rm0090(args.query, top_k=args.top))
    else:
        parser.print_help()


if __name__ == "__main__":
    main()
