import http.client

c = http.client.HTTPConnection("127.0.0.1", 6776, timeout=5)

c.request("POST", "/", body="A" * 5000)

r = c.getresponse()

assert r.status == 200
assert r.read() == b"CHAD!"

print("PASS: large HTTP message")

c.close()
