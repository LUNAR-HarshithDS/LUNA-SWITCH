#!/usr/bin/env python3
"""Luna_Board host daemon for context RGB and 1:1 EMR screen mapping.

Sends CTX:<APP> and SCREEN:<W>,<H> over USB serial to the STM32WB5MMG.
Requires: pip install pyserial
"""
import argparse
import platform
import re
import subprocess
import sys
import time

try:
    import serial
    import serial.tools.list_ports
except ImportError:
    print("Install pyserial first: pip install pyserial")
    sys.exit(1)

TEXT_APPS = ("notes", "pages", "word", "docs", "notion", "obsidian", "textedit", "notepad", "libreoffice", "mail", "slack", "discord", "messages")
CODE_APPS = ("code", "cursor", "xcode", "terminal", "iterm", "pycharm", "intellij", "sublime", "neovim", "kicad", "arduino", "platformio")
DRAW_APPS = ("krita", "photoshop", "illustrator", "clip studio", "blender", "fusion", "freecad", "figma", "gimp", "inkscape", "procreate", "affinity")
WEB_APPS  = ("chrome", "safari", "firefox", "arc", "brave", "edge", "opera")

TAB_PHYS_W_MM = 318.0
TAB_PHYS_H_MM = 178.875


def get_screen_resolution() -> tuple[int, int]:
    sys_name = platform.system()
    try:
        if sys_name == "Darwin":
            out = subprocess.check_output(
                ["osascript", "-e", 'tell application "Finder" to get bounds of window of desktop'],
                stderr=subprocess.DEVNULL,
                text=True,
                timeout=1.5,
            )
            nums = [int(x.strip()) for x in out.strip().split(",")]
            if len(nums) == 4 and nums[2] > 0 and nums[3] > 0:
                return nums[2] - nums[0], nums[3] - nums[1]
        elif sys_name == "Windows":
            import ctypes
            user32 = ctypes.windll.user32
            user32.SetProcessDPIAware()
            return int(user32.GetSystemMetrics(0)), int(user32.GetSystemMetrics(1))
        else:
            out = subprocess.check_output(["xrandr", "--current"], stderr=subprocess.DEVNULL, text=True, timeout=1.5)
            m = re.search(r"current\s+(\d+)\s+x\s+(\d+)", out)
            if m:
                return int(m.group(1)), int(m.group(2))
    except Exception:
        pass
    return 1920, 1080


def describe_natural_mapping(sw: int, sh: int, scale: float) -> str:
    r_screen = sw / max(1, sh)
    r_tab = TAB_PHYS_W_MM / TAB_PHYS_H_MM
    if r_screen >= r_tab:
        eff_w = TAB_PHYS_W_MM * scale
        eff_h = eff_w / r_screen
    else:
        eff_h = TAB_PHYS_H_MM * scale
        eff_w = eff_h * r_screen
    return f"{sw}x{sh} (ratio {r_screen:.3f}) -> {eff_w:.1f} x {eff_h:.1f} mm"


def get_active_app_name() -> str:
    sys_name = platform.system()
    try:
        if sys_name == "Darwin":
            out = subprocess.check_output(
                ["osascript", "-e", 'tell application "System Events" to get name of first application process whose frontmost is true'],
                stderr=subprocess.DEVNULL,
                text=True,
                timeout=1.0,
            )
            return out.strip().lower()
        elif sys_name == "Windows":
            ps = '(Get-Process | Where-Object {$_.MainWindowHandle -ne 0} | Sort-Object LastAccessTime -Descending | Select-Object -First 1).ProcessName'
            out = subprocess.check_output(["powershell", "-NoProfile", "-Command", ps], text=True, timeout=1.5)
            return out.strip().lower()
        else:
            out = subprocess.check_output(["xdotool", "getactivewindow", "getwindowclassname"], text=True, timeout=1.0)
            return out.strip().lower()
    except Exception:
        return ""


def classify_context(app_name: str) -> str:
    if any(k in app_name for k in DRAW_APPS):
        return "CTX:DRAW"
    if any(k in app_name for k in CODE_APPS):
        return "CTX:CODE"
    if any(k in app_name for k in TEXT_APPS):
        return "CTX:TEXT"
    if any(k in app_name for k in WEB_APPS):
        return "CTX:BROWSER"
    return "CTX:TEXT"


def find_luna_board_port():
    for p in serial.tools.list_ports.comports():
        desc = f"{p.description} {p.manufacturer}".lower()
        if any(k in desc for k in ("stm", "wb5", "luna", "usb serial", "cdc")):
            return p.device
    return None


def main():
    parser = argparse.ArgumentParser(description="Luna_Board host context and EMR mapping daemon")
    parser.add_argument("port", nargs="?", help="Serial port (auto-detected if omitted)")
    parser.add_argument("--align", choices=("center", "left", "right"), default="center",
                        help="Horizontal alignment of the 1:1 zone on the 318x178.875 mm tablet")
    parser.add_argument("--scale", type=float, default=1.0,
                        help="Active area scale (0.50..1.00)")
    args = parser.parse_args()

    port = args.port or find_luna_board_port()
    if not port:
        print("Luna_Board serial port not found. Pass it explicitly: python3 luna_context_daemon.py /dev/cu.usbmodemXXXX")
        sys.exit(1)

    scale = min(1.0, max(0.5, args.scale))
    print(f"Connected to {port}")
    last_ctx = None
    last_res = None
    last_res_check = 0.0

    with serial.Serial(port, 115200, timeout=0.05) as ser:
        ser.write(f"ALIGN:{args.align.upper()}\n".encode("ascii"))
        ser.write(f"SCALE:{scale:.2f}\n".encode("ascii"))

        while True:
            now = time.monotonic()
            if now - last_res_check >= 2.0:
                last_res_check = now
                res = get_screen_resolution()
                if res != last_res:
                    ser.write(f"SCREEN:{res[0]},{res[1]}\n".encode("ascii"))
                    print(f"  map: {describe_natural_mapping(res[0], res[1], scale)} [{args.align}]")
                    last_res = res

            app = get_active_app_name()
            ctx = classify_context(app)
            if ctx != last_ctx:
                ser.write(f"{ctx}\n".encode("ascii"))
                print(f"  app='{app}' -> {ctx}")
                last_ctx = ctx

            time.sleep(0.25)


if __name__ == "__main__":
    main()
