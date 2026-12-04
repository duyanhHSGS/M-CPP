import http.client
import json
from concurrent.futures import ThreadPoolExecutor
from time import perf_counter

BODY = json.dumps({"jsonrpc": "2.0", "method": "ping", "id": 67})


def request(_):
    start = perf_counter()
    c = http.client.HTTPConnection("127.0.0.1", 6776, timeout=5)

    try:
        c.request("POST", "/", BODY)
        r = c.getresponse()
        result = json.loads(r.read())

        success = (
            r.status == 200 and result.get("result") == {} and result.get("id") == 67
        )
    except Exception:  # noqa: BLE001
        success = False
    finally:
        c.close()

    return perf_counter() - start, success


def benchmark(workers, total=1000):
    start = perf_counter()

    with ThreadPoolExecutor(max_workers=workers) as pool:
        results = list(pool.map(request, range(total)))

    elapsed = perf_counter() - start
    latencies = sorted(r[0] for r in results)
    errors = sum(not r[1] for r in results)

    p95 = latencies[(95 * total + 99) // 100 - 1]

    print(
        f"Clients: {workers:3} | "
        f"RPS: {total / elapsed:.2f} | "
        f"p95: {p95 * 1000:.2f} ms | "
        f"Errors: {errors / total:.2%}"
    )


if __name__ == "__main__":
    for workers in (1, 10, 50, 100):
        benchmark(workers)
