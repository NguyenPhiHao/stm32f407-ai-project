"""
Cong cu tra cuu thanh ghi STM32F407VG tu file CMSIS-SVD (ho tro derivedFrom).
Co the dung qua CLI hoac import vao AI Agent.

Vi du CLI:
    python ai_agent/src/svd_lookup.py --list-peripherals
    python ai_agent/src/svd_lookup.py --peripheral GPIOD
    python ai_agent/src/svd_lookup.py --peripheral RCC --register AHB1ENR
    python ai_agent/src/svd_lookup.py --search MODER
"""

from __future__ import annotations

import argparse
import glob
import re
import xml.etree.ElementTree as ET
from pathlib import Path
from typing import Any

PROJECT_ROOT = Path(__file__).resolve().parent.parent
DOCS_DIR = PROJECT_ROOT / "docs"


def find_svd_file(svd_path: str | None = None) -> Path:
    if svd_path:
        p = Path(svd_path)
        if p.exists():
            return p
        raise FileNotFoundError(f"Khong tim thay file SVD: {svd_path}")

    candidates = sorted(glob.glob(str(DOCS_DIR / "*.svd")))
    if not candidates:
        raise FileNotFoundError(
            f"Khong tim thay file .svd nao trong thu muc {DOCS_DIR}. "
            "Hay tai file STM32F407.svd dat vao thu muc docs/."
        )
    for c in candidates:
        if "407" in Path(c).name.lower():
            return Path(c)
    return Path(candidates[0])


def _clean_text(text: str | None) -> str:
    if not text:
        return ""
    return re.sub(r"\s+", " ", text).strip()


def _parse_int(val: str | None, default: int = 0) -> int:
    if not val:
        return default
    val = val.strip()
    try:
        return int(val, 0)
    except ValueError:
        return default


class SVDDatabase:
    def __init__(self, svd_path: str | None = None):
        self.svd_file = find_svd_file(svd_path)
        self.peripherals: dict[str, dict[str, Any]] = {}
        self._load()

    def _load(self) -> None:
        tree = ET.parse(self.svd_file)
        root = tree.getroot()

        raw_elements: dict[str, ET.Element] = {}
        for periph in root.findall(".//peripherals/peripheral"):
            name = _clean_text(periph.findtext("name"))
            if name:
                raw_elements[name.upper()] = periph

        for name_upper, periph in raw_elements.items():
            base_addr = _parse_int(periph.findtext("baseAddress"))
            desc = _clean_text(periph.findtext("description"))
            derived_from = periph.attrib.get("derivedFrom")

            regs_elem = periph.find("registers")
            if regs_elem is None and derived_from:
                parent = raw_elements.get(derived_from.upper())
                if parent is not None:
                    regs_elem = parent.find("registers")
                    if not desc:
                        desc = _clean_text(parent.findtext("description"))

            registers: dict[str, dict[str, Any]] = {}
            if regs_elem is not None:
                for reg in regs_elem.findall("register"):
                    rname = _clean_text(reg.findtext("name"))
                    if not rname:
                        continue
                    offset = _parse_int(reg.findtext("addressOffset"))
                    reset_val = _clean_text(reg.findtext("resetValue")) or "0x0"
                    rdesc = _clean_text(reg.findtext("description"))
                    access = _clean_text(reg.findtext("access")) or "read-write"

                    fields = []
                    for f in reg.findall("./fields/field"):
                        fname = _clean_text(f.findtext("name"))
                        boff = _parse_int(f.findtext("bitOffset"))
                        bwid = _parse_int(f.findtext("bitWidth"), 1)
                        fdesc = _clean_text(f.findtext("description"))
                        faccess = _clean_text(f.findtext("access")) or access
                        fields.append({
                            "name": fname,
                            "bitOffset": boff,
                            "bitWidth": bwid,
                            "access": faccess,
                            "description": fdesc,
                        })
                    fields.sort(key=lambda x: x["bitOffset"])

                    registers[rname.upper()] = {
                        "name": rname,
                        "offset": offset,
                        "abs_address": base_addr + offset,
                        "resetValue": reset_val,
                        "access": access,
                        "description": rdesc,
                        "fields": fields,
                    }

            self.peripherals[name_upper] = {
                "name": _clean_text(periph.findtext("name")),
                "baseAddress": base_addr,
                "derivedFrom": derived_from,
                "description": desc,
                "registers": registers,
            }

    def list_peripherals(self) -> str:
        lines = [f"SVD file: {self.svd_file.name} ({len(self.peripherals)} ngoai vi)"]
        for key in sorted(self.peripherals.keys()):
            p = self.peripherals[key]
            lines.append(
                f"  - {p['name']:12s} | Base: 0x{p['baseAddress']:08X} | "
                f"{len(p['registers']):2d} thanh ghi | {p['description'][:60]}"
            )
        return "\n".join(lines)

    def list_registers(self, peripheral_name: str) -> str:
        p = self.peripherals.get(peripheral_name.upper())
        if not p:
            matches = [k for k in self.peripherals if peripheral_name.upper() in k]
            hint = f" Goi y: {', '.join(sorted(matches)[:10])}" if matches else ""
            return f"Khong tim thay ngoai vi '{peripheral_name}'.{hint}"

        lines = [
            f"Ngoai vi: {p['name']} (Base: 0x{p['baseAddress']:08X})",
            f"Mo ta: {p['description']}",
            "Danh sach thanh ghi:",
        ]
        regs = sorted(p["registers"].values(), key=lambda r: r["offset"])
        for r in regs:
            lines.append(
                f"  - {r['name']:15s} | Offset: 0x{r['offset']:03X} | "
                f"Dia chi: 0x{r['abs_address']:08X} | {r['description'][:65]}"
            )
        return "\n".join(lines)

    def lookup_register(self, peripheral_name: str, register_name: str) -> str:
        p = self.peripherals.get(peripheral_name.upper())
        if not p:
            return f"Khong tim thay ngoai vi '{peripheral_name}'."

        r = p["registers"].get(register_name.upper())
        if not r:
            matches = [k for k in p["registers"] if register_name.upper() in k]
            hint = f" Goi y: {', '.join(sorted(matches)[:10])}" if matches else ""
            return f"Khong tim thay thanh ghi '{register_name}' trong {p['name']}.{hint}"

        lines = [
            f"=== {p['name']}->{r['name']} ===",
            f"Base Address : 0x{p['baseAddress']:08X}",
            f"Offset       : 0x{r['offset']:03X}",
            f"Dia chi thuc : 0x{r['abs_address']:08X}",
            f"Reset Value  : {r['resetValue']} | Access: {r['access']}",
            f"Mo ta        : {r['description']}",
            "Cac bitfield:",
        ]
        for f in r["fields"]:
            lsb = f["bitOffset"]
            msb = lsb + f["bitWidth"] - 1
            bit_range = f"[{lsb}]" if msb == lsb else f"[{msb}:{lsb}]"
            lines.append(
                f"  - {bit_range:7s} {f['name']:16s} ({f['access']}): {f['description']}"
            )
        return "\n".join(lines)

    def search(self, keyword: str, limit: int = 25) -> str:
        kw = keyword.upper()
        hits = []
        for pname in sorted(self.peripherals.keys()):
            p = self.peripherals[pname]
            for rname, r in p["registers"].items():
                if kw in rname or kw in r["description"].upper():
                    hits.append(
                        f"{p['name']}.{r['name']} (0x{r['abs_address']:08X}) - {r['description'][:65]}"
                    )
                else:
                    for f in r["fields"]:
                        if kw in f["name"].upper():
                            hits.append(
                                f"{p['name']}.{r['name']}.{f['name']} "
                                f"[bit {f['bitOffset']}] (0x{r['abs_address']:08X})"
                            )
                if len(hits) >= limit:
                    break
            if len(hits) >= limit:
                break
        if not hits:
            return f"Khong tim thay ket qua nao cho '{keyword}'."
        return f"Tim thay {len(hits)} ket qua cho '{keyword}':\n" + "\n".join(f"  - {h}" for h in hits)


def lookup_register(peripheral: str, register: str, svd_path: str | None = None) -> str:
    return SVDDatabase(svd_path).lookup_register(peripheral, register)


def list_registers(peripheral: str, svd_path: str | None = None) -> str:
    return SVDDatabase(svd_path).list_registers(peripheral)


def main() -> None:
    parser = argparse.ArgumentParser(description="Tra cuu thanh ghi STM32F407VG tu CMSIS-SVD")
    parser.add_argument("--svd", default=None, help="Duong dan file .svd (mac dinh tim trong docs/)")
    parser.add_argument("--list-peripherals", action="store_true", help="Liet ke tat ca ngoai vi")
    parser.add_argument("--peripheral", "-p", help="Ten ngoai vi (vd: RCC, GPIOD, CAN1, USART2, TIM2)")
    parser.add_argument("--register", "-r", help="Ten thanh ghi (vd: AHB1ENR, MODER, MCR, CR1)")
    parser.add_argument("--search", "-s", help="Tim kiem ten thanh ghi hoac bitfield")
    args = parser.parse_args()

    db = SVDDatabase(args.svd)
    if args.list_peripherals:
        print(db.list_peripherals())
    elif args.search:
        print(db.search(args.search))
    elif args.peripheral and args.register:
        print(db.lookup_register(args.peripheral, args.register))
    elif args.peripheral:
        print(db.list_registers(args.peripheral))
    else:
        parser.print_help()


if __name__ == "__main__":
    main()
