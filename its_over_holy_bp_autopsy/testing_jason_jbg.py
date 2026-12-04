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

print("ALL PASSED")
