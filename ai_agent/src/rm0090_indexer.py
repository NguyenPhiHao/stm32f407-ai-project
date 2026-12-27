"""
Trich xuat file PDF Reference Manual RM0090 (STM32F407VG) sang chi muc tim kiem nhanh
(JSON + Markdown) de AI Agent tra cuu tuc thoi ma khong ton token.

Cach chay:
    python ai_agent/src/rm0090_indexer.py
"""

from __future__ import annotations

import argparse
import glob
import json
import re
from pathlib import Path

from pypdf import PdfReader

PROJECT_ROOT = Path(__file__).resolve().parent.parent
DOCS_DIR = PROJECT_ROOT / "docs"
OUT_MD_DIR = DOCS_DIR / "rm0090_md"


def find_rm0090_pdf(pdf_path: str | None = None) -> Path:
    if pdf_path:
        p = Path(pdf_path)
        if p.exists():
            return p
        raise FileNotFoundError(f"Khong tim thay file PDF: {pdf_path}")

    candidates = sorted(glob.glob(str(DOCS_DIR / "*.pdf")))
    if not candidates:
        raise FileNotFoundError(
            f"Khong tim thay file PDF nao trong {DOCS_DIR}. "
            "Hay tai RM0090 PDF va luu vao thu muc docs/rm0090.pdf."
        )
    for c in candidates:
        name = Path(c).name.lower()
        if "rm0090" in name or "dm00031020" in name or "407" in name:
            return Path(c)
    return Path(candidates[0])


def clean_page_text(text: str) -> str:
    text = text.replace("\r\n", "\n").replace("\r", "\n")
    text = re.sub(r"[ \t]+", " ", text)
    text = re.sub(r"\n{3,}", "\n\n", text)
    return text.strip()


def index_pdf(pdf_path: str | None = None, chunk_pages: int = 25) -> None:
    pdf_file = find_rm0090_pdf(pdf_path)
    OUT_MD_DIR.mkdir(parents=True, exist_ok=True)

    print(f"Dang doc file: {pdf_file.name} ...")
    reader = PdfReader(str(pdf_file))
    total_pages = len(reader.pages)
    print(f"Tong so trang: {total_pages}")

    pages_index = []
    md_buffer = []
    start_page = 1

    for idx, page in enumerate(reader.pages, start=1):
        raw_text = page.extract_text() or ""
        text = clean_page_text(raw_text)

        pages_index.append({"page": idx, "text": text})
        md_buffer.append(f"## Page {idx}\n\n{text}\n")

        if idx % chunk_pages == 0 or idx == total_pages:
            md_name = f"pages_{start_page:04d}_{idx:04d}.md"
            (OUT_MD_DIR / md_name).write_text("\n".join(md_buffer), encoding="utf-8")
            md_buffer = []
            start_page = idx + 1

        if idx % 150 == 0 or idx == total_pages:
            print(f"  Da xu ly {idx}/{total_pages} trang...")

    index_file = OUT_MD_DIR / "index.json"
    with index_file.open("w", encoding="utf-8") as f:
        json.dump(
            {"source_pdf": pdf_file.name, "total_pages": total_pages, "pages": pages_index},
            f,
            ensure_ascii=False,
        )

    print(f"\nHoan tat! Da luu chi muc tai: {index_file}")
    print('Bay gio ban co the tim kiem bang: python ai_agent/src/doc_search.py "bxCAN bit timing"')


def main() -> None:
    parser = argparse.ArgumentParser(description="Tao chi muc tim kiem cho RM0090 PDF (STM32F407)")
    parser.add_argument("--pdf", default=None, help="Duong dan file RM0090 PDF")
    args = parser.parse_args()
    index_pdf(args.pdf)


if __name__ == "__main__":
    main()
