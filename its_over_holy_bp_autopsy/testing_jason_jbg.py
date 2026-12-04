import http.client
import json

c = http.client.HTTPConnection(
    "127.0.0.1", 6776, timeout=5
)

request = {
    "jsonrpc": "2.0",
    "method": "ping",
    "id": 67
}

c.request(
    "POST",
    "/",
    body=json.dumps(request),
    headers={"Content-Type": "application/json"}
)

r = c.getresponse()
result = json.loads(r.read())

print(r.status)
print(result)

c.close()