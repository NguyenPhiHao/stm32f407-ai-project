"""
Tao cay thu muc dong tu file Prompt (ai_agent/prompts/00_init_structure.md).
Chi can sua cay thu muc trong file .md roi chay script nay (0 token AI, khong hardcode thu muc).

Cach chay:
    python ai_agent/src/tree_builder.py
    python ai_agent/src/tree_builder.py --module Port
    python ai_agent/src/tree_builder.py --prompt ai_agent/prompts/00_init_structure.md --dry-run
"""

from __future__ import annotations

import argparse
import re
from pathlib import Path

SRC_DIR = Path(__file__).resolve().parent
AGENT_ROOT = SRC_DIR.parent
REPO_ROOT = AGENT_ROOT.parent
DEFAULT_PROMPT = AGENT_ROOT / "prompts" / "00_init_structure.md"


def parse_tree_directories(md_text: str, module_name: str | None = None) -> list[str]:
    """Doc cay ASCII (├── / └──) tu file Markdown va tra ve danh sach duong dan thu muc."""
    dirs: list[str] = []
    # stack luu cac cap (depth, folder_name)
    stack: list[tuple[int, str]] = []

    for raw_line in md_text.splitlines():
        # Bo phan comment sau dau #
        line = raw_line.split("#", 1)[0].rstrip()
        if not line.strip():
            continue

        # 1. Dong goc (vd: STM32F407VG/) khong co ky tu nhanh
        if re.match(r"^[A-Za-z0-9_\-\.]+/$", line.strip()):
            root_name = line.strip().rstrip("/")
            stack = [(-1, root_name)]
            dirs.append(root_name)
            continue

        # 2. Dong nhanh cay (co ├── hoac └──)
        m = re.search(r"(├──|└──)\s*(.+)$", line)
        if not m or not stack:
            continue

        prefix_len = m.start(1)
        node_raw = m.group(2).strip()

        # Chi tao thu muc (ket thuc bang '/'), bo qua ten file (vd: CMakeLists.txt)
        if not node_raw.endswith("/"):
            continue

        folder_name = node_raw.rstrip("/")
        if "<Module>" in folder_name:
            if not module_name:
                # Bo qua placeholder <Module> khi tao khung tong
                continue
            folder_name = folder_name.replace("<Module>", module_name)

        # Lui stack ve dung cha dua theo do thut le
        while stack and stack[-1][0] >= prefix_len:
            stack.pop()

        # Neu nut cha bi bo qua (vi la <Module> khi khong truyen --module), kiem tra depth
        if not stack:
            continue

        # Neu parent la <Module> da bi bo qua thi dong con (include/, src/) se co depth lon hon cha that > 4
        parent_depth = stack[-1][0]
        if parent_depth >= 0 and (prefix_len - parent_depth) > 5:
            continue

        stack.append((prefix_len, folder_name))
        rel_path = "/".join(name for _, name in stack)
        dirs.append(rel_path)

    # Loai trung lap giu thu tu
    seen = set()
    unique_dirs = []
    for d in dirs:
        if d not in seen:
            seen.add(d)
            unique_dirs.append(d)
    return unique_dirs


def build_folders(prompt_file: Path, base_dir: Path, module_name: str | None = None, dry_run: bool = False) -> None:
    if not prompt_file.exists():
        raise FileNotFoundError(f"Khong tim thay file prompt: {prompt_file}")

    md_text = prompt_file.read_text(encoding="utf-8")
    rel_dirs = parse_tree_directories(md_text, module_name=module_name)

    if not rel_dirs:
        print("Khong tim thay thu muc nao trong file prompt.")
        return

    created = 0
    existed = 0
    print(f"Doc cau truc tu: {prompt_file.name} (tong {len(rel_dirs)} thu muc)")
    for rel in rel_dirs:
        target = base_dir / rel
        if dry_run:
            print(f"  [DRY-RUN] {rel}/")
            continue
        if target.exists():
            existed += 1
        else:
            target.mkdir(parents=True, exist_ok=True)
            created += 1
            print(f"  + Created: {rel}/")
        # Dat .gitkeep neu thu muc dang trong hoan toan
        if not any(target.iterdir()):
            (target / ".gitkeep").write_text("", encoding="utf-8")

    if not dry_run:
        print(f"\nHoan tat! Tao moi: {created} thu muc | Da ton tai: {existed} thu muc.")


def main() -> None:
    parser = argparse.ArgumentParser(description="Tao cay thu muc dong tu Prompt Markdown")
    parser.add_argument("--prompt", default=str(DEFAULT_PROMPT), help="Duong dan file prompt chua cay thu muc")
    parser.add_argument("--base", default=str(REPO_ROOT), help="Thu muc goc de tao cay")
    parser.add_argument("--module", default=None, help="Ten module de thay the <Module> (vd: Port, Dio, Can)")
    parser.add_argument("--dry-run", action="store_true", help="Chi in thu muc se tao, khong ghi xuong dia")
    args = parser.parse_args()

    build_folders(Path(args.prompt), Path(args.base), module_name=args.module, dry_run=args.dry_run)


if __name__ == "__main__":
    main()
