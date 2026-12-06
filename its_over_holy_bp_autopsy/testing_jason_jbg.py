import http.client
import json


def rpc(method, params=None):
    c = http.client.HTTPConnection("127.0.0.1", 6776, timeout=5)

    request = {"jsonrpc": "2.0", "method": method, "id": 67}

    if params is not None:
        request["params"] = params

    try:
        c.request("POST", "/", json.dumps(request))
        return json.loads(c.getresponse().read())
    finally:
        c.close()


assert rpc("ping")["result"] == {}
print("PASS: ping")

assert rpc("echo", {"a": 67})["result"] == {"a": 67}
print("PASS: echo")

assert rpc("banana")["error"]["code"] == -32601
print("PASS: unknown method")

# list the gears
response = rpc("tools/list")
print(response)

# actually inject it
# counter tool
response = rpc(
    "tools/call", {"name": "counter.get_accutane_10mg_count", "arguments": {}}
)

print(response)
assert "result" in response
assert not response["result"].get("isError", False)

# tts
response = rpc(
    "tools/call",
    {
        "name": "tts.speak1",
        "arguments": {"text": "USE DUTASTERIDE 0.5 miligrams RIGHT NOW"},
    },
)

print(response)
assert "result" in response
assert not response["result"].get("isError", False)

# tts speak 2, should be banned
response = rpc(
    "tools/call",
    {"name": "tts.speak2", "arguments": {"text": "Dont use dutas, i changed my mind"}},
)

assert "error" in response

print("ALL PASSED")
