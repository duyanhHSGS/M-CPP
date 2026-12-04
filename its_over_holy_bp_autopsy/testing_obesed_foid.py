import http.client
import json

c = http.client.HTTPConnection("127.0.0.1", 6776, timeout=5)

c.request("POST", "/", body="A" * 5000)

r = c.getresponse()

assert r.status == 200
result = json.loads(r.read())
assert result["error"]["code"] == -32700
print("PASS: Large malformed JSON message")
c.close()
