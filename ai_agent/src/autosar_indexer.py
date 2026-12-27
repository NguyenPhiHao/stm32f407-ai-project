"""
Quet de quy tat ca file PDF AUTOSAR R25-11 trong thu muc docs/autosar/ (bao gom cac thu muc con
nhu 04-MCAL/) va tao chi muc tim kiem nhanh docs/autosar/autosar_index.json.

Cach chay:
    python ai_agent/src/autosar_indexer.py
"""

from __future__ import annotations

import json
import re
from pathlib import Path

from pypdf import PdfReader

PROJECT_ROOT = Path(__file__).resolve().parent.parent
AUTOSAR_DIR = PROJECT_ROOT / "docs" / "autosar"
INDEX_FILE = AUTOSAR_DIR / "autosar_index.json"


def _clean_text(text: str) -> str:
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    text = re.sub(r"[ \t]+", " ", text)
    text = re.sub(r"\n{3,}", "\n\n", text)
    return text.strip()


def index_autosar_pdfs() -> None:
    AUTOSAR_DIR.mkdir(parents=True, exist_ok=True)
    pdfs = sorted(AUTOSAR_DIR.rglob("*.pdf"))
    if not pdfs:
        print(f"Chua tim thay file PDF nao trong {AUTOSAR_DIR}.")
        print("Hay tai thu muc '04-MCAL' (R25-11) vao docs/autosar/ roi chay lai.")
        return

    print(f"Tim thay {len(pdfs)} file PDF AUTOSAR R25-11. Bat dau danh chi muc...")
    all_pages = []
    doc_list = []

    for pdf_path in pdfs:
        rel_name = pdf_path.relative_to(AUTOSAR_DIR).as_posix()
        try:
            reader = PdfReader(str(pdf_path))
            num_pages = len(reader.pages)
            print(f"  + {pdf_path.name} ({num_pages} trang)")
            doc_list.append({"name": pdf_path.name, "rel_path": rel_name, "pages": num_pages})
            for idx, page in enumerate(reader.pages, start=1):
                text = _clean_text(page.extract_text() or "")
                all_pages.append({
                    "doc": pdf_path.name,
                    "rel_path": rel_name,
                    "page": idx,
                    "text": text,
                })
        except Exception as e:
            print(f"  ! Bo qua {pdf_path.name} (loi doc PDF: {e})")

    with INDEX_FILE.open("w", encoding="utf-8") as f:
        json.dump(
            {"total_docs": len(doc_list), "total_pages": len(all_pages), "docs": doc_list, "pages": all_pages},
            f,
            ensure_ascii=False,
        )

    print(f"\nHoan tat! Da danh chi muc {len(doc_list)} tai lieu ({len(all_pages)} trang) tai:")
    print(f"  {INDEX_FILE}")


if __name__ == "__main__":
    index_autosar_pdfs()
