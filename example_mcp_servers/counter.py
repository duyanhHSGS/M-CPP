from fastmcp import FastMCP

mcp = FastMCP("counter for how many accutane 10mg pills consumed")
count = 0


@mcp.tool
def get_accutane_10mg_count() -> int:
    return count


@mcp.tool
def chug_this_much_accutane_pills(amount: int = 1) -> int:
    global count
    if not 1 <= amount <= 100:
        raise ValueError("chug pills 1 to 100")
    count += amount
    return count


mcp.run()
