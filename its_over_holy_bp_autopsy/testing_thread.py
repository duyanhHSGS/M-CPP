import socket
import http.client

# Client A connects and does absolutely nothing.
a = socket.create_connection(("127.0.0.1", 6776))

# Client B connects and sends a request.
b = http.client.HTTPConnection("127.0.0.1", 6776, timeout=3)

b.request("POST", "/", body="Hello")
print(b.getresponse().read().decode())

b.close()
a.close()
