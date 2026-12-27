"""
STM32F407VG AUTOSAR R25-11 MCAL Studio UI (Tkinter Dark IDE Theme)
Khong can cai them thu vien ngoai (dung san tkinter cua Python 3.13).

Chuc nang:
- Hien thi danh sach chi tiet tat ca module MCAL + trang thai 4 lop (IP-MCAL / IPC_HW / STM32F407VG_IP / Config).
- Xem cay file & doc truc tiep ma nguon .c/.h va chinh sua Prompt chuan cua tung module.
- Nut bam chay truc tiep: GEN (AI Agent), BUILD, CLEAN, MARK DONE, GIT PUSH, INDEX DOCS, STOP.
- Cua so CMD truc tiep (Live Console) to mau log + o nhap lenh CMD hoac chat AI nhanh.

Cach chay:
    python agent_tools/mcal_studio_ui.py
    (hoac click dup file launch_ui.bat)
"""

from __future__ import annotations

import json
import os
import queue
import shutil
import subprocess
import sys
import threading
from pathlib import Path

# Fix loi kinh dien Python 3.13 + venv tren Windows khong tim thay init.tcl
_base_tcl = Path(sys.base_prefix) / "tcl"
if _base_tcl.exists():
    for _d in _base_tcl.iterdir():
        if _d.is_dir() and _d.name.startswith("tcl8."):
            os.environ.setdefault("TCL_LIBRARY", str(_d))
        elif _d.is_dir() and _d.name.startswith("tk8."):
            os.environ.setdefault("TK_LIBRARY", str(_d))

import tkinter as tk
from tkinter import messagebox, simpledialog, ttk

AGENT_TOOLS_DIR = Path(__file__).resolve().parent
AGENT_ROOT = AGENT_TOOLS_DIR.parent
PROJECT_ROOT = AGENT_ROOT.parent
FIRMWARE_ROOT = PROJECT_ROOT / "STM32F407VG"
PROMPTS_DIR = AGENT_ROOT / "prompts"
STATE_FILE = AGENT_ROOT / "state" / "project_state.json"

MCAL_MODULES = [
    ("Port", "124", "01_port.md", "Port Driver (GPIO / AF / SWD)"),
    ("Dio",  "120", "02_dio.md",  "Digital I/O Driver (BSRR Atomic)"),
    ("Mcu",  "101", "03_mcu.md",  "MCU Clock 168MHz / Reset / PWR"),
    ("Gpt",  "100", "04_gpt.md",  "General Purpose Timer (TIM2/3/5)"),
    ("Pwm",  "121", "05_pwm.md",  "PWM Driver (TIM4 CH1..CH4)"),
    ("Adc",  "123", "06_adc.md",  "ADC Driver (ADC1 12-bit)"),
    ("Spi",  "83",  "07_spi.md",  "SPI Handler/Driver (SPI1/SPI2)"),
    ("Can",  "80",  "08_can.md",  "bxCAN Driver (CAN1 500kbps)"),
]

LAYERS = ("MCAL/HLD-MCAL", "MCAL/IPC_MCAL", "MCAL/IP_MCAL", "Config")

# Bang mau Dark IDE (VS Code Dark+)
C_BG       = "#1e1e1e"
C_PANEL    = "#252526"
C_HEADER   = "#2d2d30"
C_BORDER   = "#3e3e42"
C_FG       = "#d4d4d4"
C_MUTED    = "#9cdcfe"
C_ACCENT   = "#0e639c"
C_GREEN    = "#4ec9b0"
C_YELLOW   = "#dcdcaa"
C_ORANGE   = "#ce9178"
C_RED      = "#f44747"


def _python_exe() -> str:
    venv_py = PROJECT_ROOT / ".venv" / "Scripts" / "python.exe"
    if venv_py.exists():
        return str(venv_py)
    return sys.executable


class McalStudioApp(tk.Tk):
    def __init__(self) -> None:
        super().__init__()
        self.title("STM32F407VG AUTOSAR R25-11 — MCAL Studio & AI Agent")
        self.geometry("1320x820")
        self.minsize(1050, 680)
        self.configure(bg=C_BG)

        self.log_queue: queue.Queue[tuple[str, str]] = queue.Queue()
        self.current_proc: subprocess.Popen | None = None
        self.is_running = False
        self.selected_module = "Port"
        self.current_prompt_path: Path | None = None

        self._setup_styles()
        self._build_ui()
        self.refresh_modules()
        self.after(80, self._drain_log_queue)

    def _setup_styles(self) -> None:
        style = ttk.Style(self)
        style.theme_use("clam")

        style.configure(".", background=C_BG, foreground=C_FG, font=("Segoe UI", 9))
        style.configure("TFrame", background=C_BG)
        style.configure("Panel.TFrame", background=C_PANEL)
        style.configure("Header.TFrame", background=C_HEADER)
        style.configure("TLabel", background=C_BG, foreground=C_FG)
        style.configure("Header.TLabel", background=C_HEADER, foreground=C_FG, font=("Segoe UI", 10, "bold"))
        style.configure("PanelTitle.TLabel", background=C_PANEL, foreground=C_MUTED, font=("Segoe UI", 9, "bold"))

        style.configure(
            "Treeview",
            background=C_PANEL,
            foreground=C_FG,
            fieldbackground=C_PANEL,
            rowheight=26,
            borderwidth=0,
            font=("Segoe UI", 9),
        )
        style.configure(
            "Treeview.Heading",
            background=C_HEADER,
            foreground=C_MUTED,
            relief="flat",
            font=("Segoe UI", 9, "bold"),
        )
        style.map("Treeview", background=[("selected", "#094771")], foreground=[("selected", "#ffffff")])

        style.configure("TNotebook", background=C_BG, borderwidth=0)
        style.configure("TNotebook.Tab", background=C_HEADER, foreground=C_FG, padding=(12, 6))
        style.map("TNotebook.Tab", background=[("selected", C_PANEL)], foreground=[("selected", C_GREEN)])

        style.configure("Horizontal.TProgressbar", troughcolor=C_HEADER, background=C_GREEN, thickness=8)

    def _make_btn(self, parent, text, cmd, bg="#3a3d41", fg="#ffffff"):
        btn = tk.Button(
            parent,
            text=text,
            command=cmd,
            bg=bg,
            fg=fg,
            activebackground="#1177bb",
            activeforeground="#ffffff",
            relief="flat",
            padx=10,
            pady=5,
            cursor="hand2",
            font=("Segoe UI", 9, "bold"),
        )
        return btn

    def _build_ui(self) -> None:
        # 1. TOP TOOLBAR
        top = tk.Frame(self, bg=C_HEADER, height=48, padx=10, pady=6)
        top.pack(fill="x", side="top")

        tk.Label(
            top,
            text="STM32F407VGT6  |  AUTOSAR R25-11 MCAL Studio",
            bg=C_HEADER,
            fg=C_GREEN,
            font=("Segoe UI", 11, "bold"),
        ).pack(side="left", padx=(4, 16))

        self.btn_tree = self._make_btn(top, "📂 TẠO FOLDER", self.action_gen_folders, bg="#6c5ce7")
        self.btn_tree.pack(side="left", padx=3)

        self.btn_gen = self._make_btn(top, "▶ GEN (AI)", self.action_gen_module, bg="#0e639c")
        self.btn_gen.pack(side="left", padx=3)

        self.btn_build = self._make_btn(top, "🔨 BUILD", self.action_build, bg="#2d7d46")
        self.btn_build.pack(side="left", padx=3)

        self.btn_clean = self._make_btn(top, "🧹 CLEAN BUILD", self.action_clean_build, bg="#5a4b2c")
        self.btn_clean.pack(side="left", padx=3)

        self.btn_done = self._make_btn(top, "✔ MARK DONE", self.action_mark_done, bg="#3c6e71")
        self.btn_done.pack(side="left", padx=3)

        self.btn_git = self._make_btn(top, "📦 GIT PUSH", self.action_git_push, bg="#4b3f72")
        self.btn_git.pack(side="left", padx=3)

        self.btn_refresh = self._make_btn(top, "🔄 REFRESH", self.refresh_modules, bg="#3a3d41")
        self.btn_refresh.pack(side="left", padx=3)

        self.btn_stop = self._make_btn(top, "⏹ STOP", self.action_stop, bg="#a1260d")
        self.btn_stop.pack(side="right", padx=3)

        self.status_lbl = tk.Label(
            top, text="IDLE", bg=C_HEADER, fg=C_YELLOW, font=("Consolas", 9, "bold")
        )
        self.status_lbl.pack(side="right", padx=12)

        # 2. MAIN VERTICAL PANED WINDOW (Top Workspace + Bottom CMD Console)
        v_pane = tk.PanedWindow(self, orient="vertical", bg=C_BORDER, sashwidth=5, sashrelief="flat")
        v_pane.pack(fill="both", expand=True)

        # 2A. UPPER HORIZONTAL PANED WINDOW (Left Modules + Right Detail)
        h_pane = tk.PanedWindow(v_pane, orient="horizontal", bg=C_BORDER, sashwidth=5, sashrelief="flat")
        v_pane.add(h_pane, minsize=340, height=460)

        # LEFT: MODULE LIST
        left_frame = tk.Frame(h_pane, bg=C_PANEL)
        h_pane.add(left_frame, minsize=320, width=410)

        tk.Label(
            left_frame,
            text="DANH SÁCH MODULE MCAL (R25-11)",
            bg=C_HEADER,
            fg=C_MUTED,
            anchor="w",
            padx=10,
            pady=6,
            font=("Segoe UI", 9, "bold"),
        ).pack(fill="x")

        cols = ("module", "id", "status", "layers")
        self.mod_tree = ttk.Treeview(left_frame, columns=cols, show="headings", selectmode="browse")
        self.mod_tree.heading("module", text="Module")
        self.mod_tree.heading("id", text="ID")
        self.mod_tree.heading("status", text="Trạng thái")
        self.mod_tree.heading("layers", text="4 Lớp (Files)")
        self.mod_tree.column("module", width=85, anchor="w")
        self.mod_tree.column("id", width=45, anchor="center")
        self.mod_tree.column("status", width=95, anchor="center")
        self.mod_tree.column("layers", width=165, anchor="w")
        self.mod_tree.pack(fill="both", expand=True, padx=4, pady=4)
        self.mod_tree.bind("<<TreeviewSelect>>", self._on_module_select)

        self.mod_tree.tag_configure("DONE", foreground=C_GREEN)
        self.mod_tree.tag_configure("READY", foreground=C_YELLOW)
        self.mod_tree.tag_configure("EMPTY", foreground="#888888")

        # RIGHT: MODULE DETAIL NOTEBOOK
        right_frame = tk.Frame(h_pane, bg=C_BG)
        h_pane.add(right_frame, minsize=500)

        self.mod_header_lbl = tk.Label(
            right_frame,
            text="Chi tiết module: Port",
            bg=C_HEADER,
            fg="#ffffff",
            anchor="w",
            padx=10,
            pady=6,
            font=("Segoe UI", 10, "bold"),
        )
        self.mod_header_lbl.pack(fill="x")

        self.notebook = ttk.Notebook(right_frame)
        self.notebook.pack(fill="both", expand=True)

        # TAB 1: CÂY FILE 4 LỚP + XEM CODE
        tab_files = tk.Frame(self.notebook, bg=C_BG)
        self.notebook.add(tab_files, text="📁 Cấu trúc 4 lớp & Mã nguồn")

        file_pane = tk.PanedWindow(tab_files, orient="horizontal", bg=C_BORDER, sashwidth=4)
        file_pane.pack(fill="both", expand=True)

        self.file_tree = ttk.Treeview(file_pane, show="tree")
        file_pane.add(self.file_tree, width=270, minsize=200)
        self.file_tree.bind("<<TreeviewSelect>>", self._on_file_select)

        code_box = tk.Frame(file_pane, bg=C_BG)
        file_pane.add(code_box, minsize=300)

        self.code_path_lbl = tk.Label(
            code_box, text="Chọn 1 file bên trái để xem nội dung...", bg=C_PANEL, fg=C_MUTED, anchor="w", padx=8, pady=4
        )
        self.code_path_lbl.pack(fill="x")

        self.code_text = tk.Text(
            code_box,
            bg="#1a1a1a",
            fg=C_FG,
            insertbackground="#ffffff",
            font=("Consolas", 10),
            wrap="none",
            borderwidth=0,
            padx=8,
            pady=6,
        )
        code_scroll_y = ttk.Scrollbar(code_box, orient="vertical", command=self.code_text.yview)
        code_scroll_x = ttk.Scrollbar(code_box, orient="horizontal", command=self.code_text.xview)
        self.code_text.configure(yscrollcommand=code_scroll_y.set, xscrollcommand=code_scroll_x.set)
        code_scroll_y.pack(side="right", fill="y")
        code_scroll_x.pack(side="bottom", fill="x")
        self.code_text.pack(fill="both", expand=True)

        # TAB 2: PROMPT CHUẨN CỦA MODULE (CÓ THỂ SỬA & LƯU)
        tab_prompt = tk.Frame(self.notebook, bg=C_BG)
        self.notebook.add(tab_prompt, text="📝 Prompt chuẩn (GEN)")

        p_bar = tk.Frame(tab_prompt, bg=C_PANEL, padx=8, pady=4)
        p_bar.pack(fill="x")
        self.prompt_file_lbl = tk.Label(p_bar, text="prompts/01_port.md", bg=C_PANEL, fg=C_YELLOW)
        self.prompt_file_lbl.pack(side="left")
        self._make_btn(p_bar, "💾 Lưu Prompt", self.action_save_prompt, bg="#0e639c").pack(side="right")

        self.prompt_text = tk.Text(
            tab_prompt,
            bg="#1a1a1a",
            fg=C_FG,
            insertbackground="#ffffff",
            font=("Consolas", 10),
            wrap="word",
            borderwidth=0,
            padx=10,
            pady=8,
        )
        self.prompt_text.pack(fill="both", expand=True)

        # TAB 3: TIỆN ÍCH NHANH (SVD / DOCS / BUILD ARTIFACTS)
        tab_tools = tk.Frame(self.notebook, bg=C_BG, padx=16, pady=14)
        self.notebook.add(tab_tools, text="⚙ Tiện ích & Tài liệu")

        tk.Label(
            tab_tools,
            text="Công cụ tra cứu & đánh chỉ mục nhanh",
            bg=C_BG,
            fg=C_GREEN,
            font=("Segoe UI", 10, "bold"),
        ).pack(anchor="w", pady=(0, 8))

        row1 = tk.Frame(tab_tools, bg=C_BG)
        row1.pack(fill="x", pady=4)
        self._make_btn(row1, "📚 Index RM0090 PDF", lambda: self.run_cmd(f'"{_python_exe()}" ai_agent\\src\\rm0090_indexer.py', "INDEX RM0090")).pack(side="left", padx=4)
        self._make_btn(row1, "📚 Index AUTOSAR R25-11", lambda: self.run_cmd(f'"{_python_exe()}" ai_agent\\src\\autosar_indexer.py', "INDEX AUTOSAR")).pack(side="left", padx=4)
        self._make_btn(row1, "📋 Git Status", lambda: self.run_cmd("git status", "GIT STATUS")).pack(side="left", padx=4)
        self._make_btn(row1, "🔍 Kích thước Firmware", lambda: self.run_cmd("arm-none-eabi-size STM32F407VG\\Build\\out\\stm32f407_firmware.elf", "SIZE")).pack(side="left", padx=4)

        row2 = tk.Frame(tab_tools, bg=C_BG)
        row2.pack(fill="x", pady=(14, 4))
        tk.Label(row2, text="Tra nhanh thanh ghi SVD (vd: GPIOD MODER):", bg=C_BG, fg=C_FG).pack(side="left", padx=4)
        self.svd_entry = tk.Entry(row2, bg=C_PANEL, fg="#ffffff", insertbackground="#ffffff", width=26, font=("Consolas", 10))
        self.svd_entry.insert(0, "GPIOD MODER")
        self.svd_entry.pack(side="left", padx=6)
        self._make_btn(row2, "Tra SVD", self.action_quick_svd, bg="#0e639c").pack(side="left")

        # 2B. BOTTOM: LIVE CMD CONSOLE + PROGRESS + INPUT BAR
        cmd_frame = tk.Frame(v_pane, bg=C_PANEL)
        v_pane.add(cmd_frame, minsize=220)

        cmd_hdr = tk.Frame(cmd_frame, bg=C_HEADER, padx=8, pady=4)
        cmd_hdr.pack(fill="x")
        tk.Label(cmd_hdr, text="CỬA SỔ CMD & LOG TIẾN TRÌNH (LIVE)", bg=C_HEADER, fg=C_MUTED, font=("Segoe UI", 9, "bold")).pack(side="left")

        self.progress = ttk.Progressbar(cmd_hdr, mode="indeterminate", length=180)
        self.progress.pack(side="right", padx=8)
        self._make_btn(cmd_hdr, "Xóa Log", self.clear_console, bg="#3a3d41").pack(side="right", padx=4)

        self.console = tk.Text(
            cmd_frame,
            bg="#0c0c0c",
            fg="#cccccc",
            insertbackground="#ffffff",
            font=("Consolas", 10),
            wrap="word",
            borderwidth=0,
            padx=10,
            pady=6,
        )
        c_scroll = ttk.Scrollbar(cmd_frame, orient="vertical", command=self.console.yview)
        self.console.configure(yscrollcommand=c_scroll.set)
        c_scroll.pack(side="right", fill="y")
        self.console.pack(fill="both", expand=True)

        self.console.tag_config("cmd", foreground="#569cd6", font=("Consolas", 10, "bold"))
        self.console.tag_config("ok", foreground=C_GREEN, font=("Consolas", 10, "bold"))
        self.console.tag_config("err", foreground=C_RED)
        self.console.tag_config("warn", foreground=C_YELLOW)
        self.console.tag_config("tool", foreground=C_ORANGE)
        self.console.tag_config("normal", foreground="#d4d4d4")

        # COMMAND INPUT BAR
        in_bar = tk.Frame(cmd_frame, bg=C_HEADER, padx=8, pady=6)
        in_bar.pack(fill="x", side="bottom")

        self.input_mode = tk.StringVar(value="CMD")
        mode_menu = ttk.Combobox(in_bar, textvariable=self.input_mode, values=["CMD", "AI"], width=6, state="readonly")
        mode_menu.pack(side="left", padx=(0, 6))

        self.cmd_entry = tk.Entry(
            in_bar, bg="#1a1a1a", fg="#ffffff", insertbackground="#ffffff", font=("Consolas", 10), relief="flat"
        )
        self.cmd_entry.pack(side="left", fill="x", expand=True, ipady=4, padx=(0, 6))
        self.cmd_entry.bind("<Return>", lambda _e: self.action_send_input())

        self._make_btn(in_bar, "Gửi / Chạy", self.action_send_input, bg="#0e639c").pack(side="right")

        self.append_log(f"San sang tai thu muc du an: {PROJECT_ROOT}\n", "ok")
        self.append_log("Chon 1 module ben trai roi bam [GEN (AI)] hoac [BUILD] de bat dau.\n", "normal")

    # =====================================================================
    # QUAN LY MODULE & FILE TREE
    # =====================================================================

    def _load_state(self) -> dict:
        if STATE_FILE.exists():
            try:
                return json.loads(STATE_FILE.read_text(encoding="utf-8"))
            except Exception:
                pass
        return {"modules": {}}

    def _count_module_files(self, mod: str) -> dict[str, list[Path]]:
        res: dict[str, list[Path]] = {}
        for layer in LAYERS:
            d = FIRMWARE_ROOT / layer / mod
            if d.exists():
                res[layer] = sorted(p for p in d.rglob("*") if p.is_file())
            else:
                res[layer] = []
        return res

    def refresh_modules(self) -> None:
        state = self._load_state()
        mods_state = state.get("modules", {})

        for item in self.mod_tree.get_children():
            self.mod_tree.delete(item)

        for mod, mod_id, _pfile, _desc in MCAL_MODULES:
            layer_files = self._count_module_files(mod)
            total = sum(len(v) for v in layer_files.values())
            layers_ok = sum(1 for v in layer_files.values() if v)
            is_done = mods_state.get(mod, {}).get("status") == "DONE"

            if is_done:
                status_str, tag = "DONE ✔", "DONE"
            elif total > 0:
                status_str, tag = "IN PROGRESS", "READY"
            else:
                status_str, tag = "CHƯA TẠO", "EMPTY"

            layer_info = f"{layers_ok}/4 lớp ({total} file)"
            self.mod_tree.insert("", "end", iid=mod, values=(mod, mod_id, status_str, layer_info), tags=(tag,))

        if self.selected_module in [m[0] for m in MCAL_MODULES]:
            self.mod_tree.selection_set(self.selected_module)
            self._load_module_details(self.selected_module)

    def _on_module_select(self, _event=None) -> None:
        sel = self.mod_tree.selection()
        if not sel:
            return
        self.selected_module = sel[0]
        self._load_module_details(self.selected_module)

    def _load_module_details(self, mod: str) -> None:
        info = next((m for m in MCAL_MODULES if m[0] == mod), None)
        if not info:
            return
        _, mod_id, prompt_name, desc = info
        self.mod_header_lbl.configure(text=f"Module: {mod}  (Module ID: {mod_id})  —  {desc}")

        # Nap cay file 4 lop
        for item in self.file_tree.get_children():
            self.file_tree.delete(item)

        layer_files = self._count_module_files(mod)
        for layer in LAYERS:
            files = layer_files[layer]
            node_id = f"layer::{layer}"
            self.file_tree.insert("", "end", iid=node_id, text=f"📂 STM32F407VG/{layer}/{mod} ({len(files)})", open=True)
            for fpath in files:
                rel = fpath.relative_to(PROJECT_ROOT).as_posix()
                self.file_tree.insert(node_id, "end", iid=f"file::{rel}", text=f"📄 {fpath.name}")

        # Nap noi dung Prompt chuan
        pfile = PROMPTS_DIR / prompt_name
        self.current_prompt_path = pfile
        self.prompt_file_lbl.configure(text=f"ai_agent/prompts/{prompt_name}")
        self.prompt_text.delete("1.0", "end")
        if pfile.exists():
            self.prompt_text.insert("1.0", pfile.read_text(encoding="utf-8"))
        else:
            self.prompt_text.insert("1.0", f"(Chua tim thay file {pfile})")

    def _on_file_select(self, _event=None) -> None:
        sel = self.file_tree.selection()
        if not sel or not sel[0].startswith("file::"):
            return
        rel = sel[0].replace("file::", "", 1)
        fpath = PROJECT_ROOT / rel
        self.code_path_lbl.configure(text=rel)
        self.code_text.delete("1.0", "end")
        try:
            content = fpath.read_text(encoding="utf-8", errors="replace")
            self.code_text.insert("1.0", content)
        except Exception as e:
            self.code_text.insert("1.0", f"Khong doc duoc file: {e}")

    # =====================================================================
    # LIVE CONSOLE & SUBPROCESS RUNNER
    # =====================================================================

    def append_log(self, text: str, tag: str = "normal") -> None:
        self.console.insert("end", text, tag)
        self.console.see("end")

    def clear_console(self) -> None:
        self.console.delete("1.0", "end")

    def _drain_log_queue(self) -> None:
        try:
            while True:
                tag, msg = self.log_queue.get_nowait()
                if tag == "__DONE__":
                    self._on_process_finished(msg)
                else:
                    self.append_log(msg, tag)
        except queue.Empty:
            pass
        self.after(80, self._drain_log_queue)

    def _set_running(self, running: bool, label: str = "IDLE") -> None:
        self.is_running = running
        self.status_lbl.configure(text=label, fg=C_ORANGE if running else C_GREEN)
        if running:
            self.progress.start(12)
        else:
            self.progress.stop()

    def _on_process_finished(self, summary: str) -> None:
        self._set_running(False, "IDLE")
        tag = "ok" if "THÀNH CÔNG" in summary or "exit 0" in summary else "err"
        self.append_log(f"\n>>> {summary}\n", tag)
        self.refresh_modules()

    def run_cmd(self, command: str, label: str = "CMD", stdin_text: str | None = None) -> None:
        if self.is_running:
            messagebox.showwarning("Đang chạy", "Đang có tiến trình chạy trong CMD. Hãy đợi xong hoặc bấm STOP.")
            return
        self._set_running(True, f"RUNNING: {label}")
        self.append_log(f"\n$ {command}\n", "cmd")

        def worker() -> None:
            try:
                env = os.environ.copy()
                env["PYTHONIOENCODING"] = "utf-8"
                env["PYTHONUNBUFFERED"] = "1"
                proc = subprocess.Popen(
                    command,
                    cwd=str(PROJECT_ROOT),
                    shell=True,
                    stdin=subprocess.PIPE if stdin_text is not None else None,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT,
                    text=True,
                    encoding="utf-8",
                    errors="replace",
                    env=env,
                )
                self.current_proc = proc
                if stdin_text is not None and proc.stdin is not None:
                    proc.stdin.write(stdin_text)
                    proc.stdin.flush()
                    proc.stdin.close()

                assert proc.stdout is not None
                for line in proc.stdout:
                    low = line.lower()
                    if "[tool]" in low or "-> wrote" in low:
                        t = "tool"
                    elif "error" in low or "failed" in low or "loi" in low:
                        t = "err"
                    elif "warning" in low or "429" in low or "503" in low:
                        t = "warn"
                    elif "build thanh cong" in low or "text\tdata" in low:
                        t = "ok"
                    else:
                        t = "normal"
                    self.log_queue.put((t, line))

                rc = proc.wait()
                self.current_proc = None
                if rc == 0:
                    self.log_queue.put(("__DONE__", f"[{label}] HOÀN TẤT THÀNH CÔNG (exit 0)"))
                else:
                    self.log_queue.put(("__DONE__", f"[{label}] KẾT THÚC VỚI MÃ LỖI (exit {rc})"))
            except Exception as e:
                self.current_proc = None
                self.log_queue.put(("err", f"Loi thuc thi: {e}\n"))
                self.log_queue.put(("__DONE__", f"[{label}] LỖI THỰC THI"))

        threading.Thread(target=worker, daemon=True).start()

    # =====================================================================
    # ACTIONS (GEN, BUILD, CLEAN, MARK DONE, GIT, STOP)
    # =====================================================================

    def action_gen_folders(self) -> None:
        mod = self.selected_module
        py = _python_exe()
        self.run_cmd(
            f'"{py}" ai_agent\\src\\tree_builder.py --module {mod}',
            label=f"GEN FOLDERS ({mod})",
        )

    def action_gen_module(self) -> None:
        mod = self.selected_module.lower()
        py = _python_exe()
        self.run_cmd(
            f'"{py}" ai_agent\\src\\stm32_agent.py',
            label=f"GEN {self.selected_module.upper()}",
            stdin_text=f"run {mod}\nexit\n",
        )

    def action_build(self) -> None:
        cmd = (
            "cmake -S STM32F407VG/Build -B STM32F407VG/Build/out -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake -DCMAKE_BUILD_TYPE=Debug "
            "&& cmake --build STM32F407VG/Build/out"
        )
        self.run_cmd(cmd, label="BUILD")

    def action_clean_build(self) -> None:
        if self.is_running:
            return
        build_dir = FIRMWARE_ROOT / "Build" / "out"
        if build_dir.exists():
            shutil.rmtree(build_dir, ignore_errors=True)
            self.append_log("Da xoa thu muc build/.\n", "warn")
        self.action_build()

    def action_mark_done(self) -> None:
        mod = self.selected_module
        layer_files = self._count_module_files(mod)
        all_files = [p.relative_to(PROJECT_ROOT).as_posix() for flist in layer_files.values() for p in flist]
        state = self._load_state()
        state.setdefault("modules", {})[mod] = {
            "status": "DONE",
            "files": all_files,
            "note": "Da hoan thanh va build xanh. KHONG viet lai.",
        }
        STATE_FILE.parent.mkdir(parents=True, exist_ok=True)
        STATE_FILE.write_text(json.dumps(state, indent=2, ensure_ascii=False), encoding="utf-8")
        self.append_log(f"Da khoa trang thai [{mod} = DONE] ({len(all_files)} file).\n", "ok")
        self.refresh_modules()

    def action_git_push(self) -> None:
        GitPushDialog(self, self.selected_module)

    def action_save_prompt(self) -> None:
        if not self.current_prompt_path:
            return
        content = self.prompt_text.get("1.0", "end-1c")
        self.current_prompt_path.write_text(content, encoding="utf-8", newline="\n")
        self.append_log(f"Da luu prompt: {self.current_prompt_path.name}\n", "ok")

    def action_quick_svd(self) -> None:
        parts = self.svd_entry.get().strip().split()
        if not parts:
            return
        py = _python_exe()
        if len(parts) == 1:
            cmd = f'"{py}" ai_agent\\src\\svd_lookup.py -p {parts[0]}'
        else:
            cmd = f'"{py}" ai_agent\\src\\svd_lookup.py -p {parts[0]} -r {parts[1]}'
        self.run_cmd(cmd, label="SVD LOOKUP")

    def action_send_input(self) -> None:
        text = self.cmd_entry.get().strip()
        if not text:
            return
        self.cmd_entry.delete(0, "end")
        if self.input_mode.get() == "CMD":
            self.run_cmd(text, label="CMD")
        else:
            py = _python_exe()
            self.run_cmd(
                f'"{py}" ai_agent\\src\\stm32_agent.py',
                label="AI CHAT",
                stdin_text=f"{text}\nexit\n",
            )

    def action_stop(self) -> None:
        if self.current_proc and self.current_proc.poll() is None:
            try:
                self.current_proc.terminate()
                self.append_log("\n[STOP] Da dung tien trinh dang chay.\n", "warn")
            except Exception as e:
                self.append_log(f"\n[STOP] Khong dung duoc tien trinh: {e}\n", "err")



class GitPushDialog(tk.Toplevel):
    """Cua so Git Commit & Push giao dien toi: chon/tao branch, xem file thay doi, o commit rong."""

    def __init__(self, parent: McalStudioApp, default_module: str) -> None:
        super().__init__(parent)
        self.parent_app = parent
        self.title("Git Commit & Push — STM32F407VG MCAL Studio")
        self.geometry("680x500")
        self.minsize(580, 440)
        self.configure(bg=C_BG)
        self.transient(parent)
        self.grab_set()

        # Lay thong tin branch & git status hien tai
        cur_branch = self._git_out(["git", "branch", "--show-current"]) or "main"
        branches_raw = self._git_out(["git", "branch", "--format=%(refname:short)"])
        branches = [b.strip() for b in branches_raw.splitlines() if b.strip()] or [cur_branch]
        if cur_branch not in branches:
            branches.insert(0, cur_branch)
        status_text = self._git_out(["git", "status", "-s"]) or "(Khong co file thay doi)"

        # 1. CHON / TAO BRANCH
        frm_br = tk.Frame(self, bg=C_PANEL, padx=12, pady=10)
        frm_br.pack(fill="x", padx=12, pady=(12, 6))

        tk.Label(frm_br, text="Branch đích:", bg=C_PANEL, fg=C_MUTED, font=("Segoe UI", 9, "bold")).pack(side="left")
        self.branch_var = tk.StringVar(value=cur_branch)
        self.branch_cb = ttk.Combobox(frm_br, textvariable=self.branch_var, values=branches, width=28, font=("Consolas", 10))
        self.branch_cb.pack(side="left", padx=8)

        self.create_new_var = tk.BooleanVar(value=False)
        tk.Checkbutton(
            frm_br,
            text="Tạo branch mới nếu chưa có",
            variable=self.create_new_var,
            bg=C_PANEL,
            fg=C_FG,
            selectcolor=C_BG,
            activebackground=C_PANEL,
            activeforeground="#ffffff",
        ).pack(side="left", padx=8)

        # 2. DANH SACH FILE THAY DOI (GIT STATUS -S)
        tk.Label(self, text="Các file thay đổi (git status -s):", bg=C_BG, fg=C_MUTED, anchor="w", font=("Segoe UI", 9, "bold")).pack(fill="x", padx=14, pady=(6, 2))
        st_box = tk.Frame(self, bg=C_PANEL)
        st_box.pack(fill="both", expand=True, padx=12, pady=(0, 8))

        st_text = tk.Text(st_box, bg="#141414", fg=C_YELLOW, font=("Consolas", 9), height=7, borderwidth=0, padx=8, pady=6)
        st_scroll = ttk.Scrollbar(st_box, orient="vertical", command=st_text.yview)
        st_text.configure(yscrollcommand=st_scroll.set)
        st_scroll.pack(side="right", fill="y")
        st_text.pack(fill="both", expand=True)
        st_text.insert("1.0", status_text)
        st_text.configure(state="disabled")

        # 3. O NHAP NOI DUNG COMMIT RONG (MULTI-LINE) + GOI Y TIEN TO
        hdr_msg = tk.Frame(self, bg=C_BG)
        hdr_msg.pack(fill="x", padx=14, pady=(2, 4))
        tk.Label(hdr_msg, text="Nội dung Commit (hỗ trợ nhiều dòng):", bg=C_BG, fg=C_MUTED, font=("Segoe UI", 9, "bold")).pack(side="left")

        for prefix in ("feat:", "fix:", "refactor:", "docs:", "chore:"):
            tk.Button(
                hdr_msg,
                text=prefix,
                command=lambda p=prefix: self._set_prefix(p),
                bg=C_HEADER,
                fg=C_GREEN,
                relief="flat",
                padx=6,
                pady=1,
                cursor="hand2",
                font=("Consolas", 8, "bold"),
            ).pack(side="right", padx=2)

        self.msg_text = tk.Text(
            self,
            bg="#141414",
            fg="#ffffff",
            insertbackground="#ffffff",
            font=("Consolas", 10),
            height=5,
            wrap="word",
            borderwidth=1,
            highlightthickness=1,
            highlightbackground=C_BORDER,
            padx=8,
            pady=6,
        )
        self.msg_text.pack(fill="x", padx=12, pady=(0, 12))
        self.msg_text.insert("1.0", f"feat({default_module.lower()}): cap nhat module MCAL {default_module} chuan AUTOSAR R25-11")
        self.msg_text.focus_set()

        # 4. NUT HANH DONG
        btn_bar = tk.Frame(self, bg=C_BG, padx=12, pady=8)
        btn_bar.pack(fill="x", side="bottom")

        tk.Button(
            btn_bar, text="Hủy", command=self.destroy,
            bg="#3a3d41", fg="#ffffff", relief="flat", padx=14, pady=6, cursor="hand2"
        ).pack(side="right", padx=4)

        tk.Button(
            btn_bar, text="✔ Commit & Push", command=lambda: self._execute(push=True),
            bg="#2d7d46", fg="#ffffff", relief="flat", padx=16, pady=6, cursor="hand2", font=("Segoe UI", 9, "bold")
        ).pack(side="right", padx=4)

        tk.Button(
            btn_bar, text="Chỉ Commit (Local)", command=lambda: self._execute(push=False),
            bg="#0e639c", fg="#ffffff", relief="flat", padx=14, pady=6, cursor="hand2", font=("Segoe UI", 9, "bold")
        ).pack(side="right", padx=4)

    def _git_out(self, args: list[str]) -> str:
        try:
            r = subprocess.run(args, cwd=str(PROJECT_ROOT), capture_output=True, text=True, timeout=10)
            return (r.stdout or "").strip()
        except Exception:
            return ""

    def _set_prefix(self, prefix: str) -> None:
        cur = self.msg_text.get("1.0", "end-1c").strip()
        # Thay tien to cu neu co
        for p in ("feat:", "fix:", "refactor:", "docs:", "chore:"):
            if cur.startswith(p):
                cur = cur[len(p):].lstrip()
                break
        self.msg_text.delete("1.0", "end")
        self.msg_text.insert("1.0", f"{prefix} {cur}")

    def _execute(self, push: bool) -> None:
        branch = self.branch_var.get().strip()
        msg = self.msg_text.get("1.0", "end-1c").strip()
        if not branch:
            messagebox.showwarning("Thiếu Branch", "Vui lòng nhập hoặc chọn tên branch.", parent=self)
            return
        if not msg:
            messagebox.showwarning("Thiếu nội dung", "Vui lòng nhập nội dung commit.", parent=self)
            return

        # Luu noi dung commit vao file tam .git/MCAL_COMMIT_MSG de ho tro nhieu dong & ky tu dac biet an toan
        msg_file = PROJECT_ROOT / ".git" / "MCAL_COMMIT_MSG"
        msg_file.write_text(msg, encoding="utf-8")

        cur_branch = self._git_out(["git", "branch", "--show-current"])
        cmds = []
        if branch != cur_branch:
            if self.create_new_var.get():
                cmds.append(f'git checkout -B "{branch}"')
            else:
                cmds.append(f'git checkout "{branch}"')

        cmds.append("git add -A")
        cmds.append('git commit -F ".git/MCAL_COMMIT_MSG"')
        if push:
            cmds.append(f'git push -u origin "{branch}"')

        full_cmd = " && ".join(cmds)
        label = f"GIT PUSH ({branch})" if push else f"GIT COMMIT ({branch})"
        self.destroy()
        self.parent_app.run_cmd(full_cmd, label=label)


if __name__ == "__main__":
    app = McalStudioApp()
    app.mainloop()
