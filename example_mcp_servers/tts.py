import subprocess
from ctypes import CDLL, c_size_t

from fastmcp import FastMCP

mcp = FastMCP("Chad says whatever he wants")
espeak = CDLL("libespeak-ng.so.1")
espeak.espeak_Initialize(3, 0, None, 0x8000)
# optional C libs, some lunix has it bro


def check(text: str):
    if not text.strip() or len(text) > 4000 or "\0" in text:
        raise ValueError("chad cant speak such animalistic language")


@mcp.tool
def speak1(text: str) -> str:
    check(text)
    subprocess.run(
        ["spd-say", "-w", "--", text], capture_output=True, check=True, timeout=30
    )
    return "Done"


@mcp.tool
def speak2(text: str) -> str:
    check(text)
    data = text.encode()
    if espeak.espeak_Synth(data, c_size_t(len(data) + 1), 0, 1, 0, 1, None, None):
        raise RuntimeError("eSpeak failed")
    return "Done"


mcp.run()
