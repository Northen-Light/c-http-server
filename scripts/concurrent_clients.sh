#!/bin/bash

rm -rf timings/sequential
mkdir -p timings/sequential

request=$'GET /game HTTP/1.1\r\n'\
$'Host: localhost:8080\r\n'\
$'Connection: keep-alive\r\n'\
$'sec-ch-ua: "Google Chrome";v="159", "Not/A)Brand";v="8", "Chromium";v="159"\r\n'\
$'sec-ch-ua-mobile: ?0\r\n'\
$'sec-ch-ua-platform: "macOS"\r\n'\
$'Upgrade-Insecure-Requests: 1\r\n'\
$'User-Agent: Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/159.0.0.0 Safari/537.36\r\n'\
$'Accept: text/html,application/xhtml+xml,application/xml;q=0.9,image/jxl,image/avif,image/webp,image/apng,*/*;q=0.8,application/signed-exchange;v=b3;q=0.7\r\n'\
$'Sec-Fetch-Site: none\r\n'\
$'Sec-Fetch-Mode: navigate\r\n'\
$'Sec-Fetch-User: ?1\r\n'\
$'Sec-Fetch-Dest: document\r\n'\
$'Accept-Encoding: gzip, deflate, br, zstd\r\n'\
$'Accept-Language: en-IN,en-US;q=0.9,en-GB;q=0.8,en;q=0.7\r\n'\
$'\r\n'

count=100
output="timings/sequential/results.txt"

# Launch concurrent clients
for ((i=1; i<=count; i++)); do
    (
        result=$(./build/sender "$request" 2>&1)
        printf "Client ID: %d\n%s\n\n" "$i" "$result"
    ) >> "$output" &
done

wait

# Calculate and append statistics
awk -v total="$count" '/Time taken/ {
    sub(/Time taken : /, "")
    value = $1 + 0

    if (count == 0 || value < min)
        min = value

    if (count == 0 || value > max)
        max = value

    sum += value
    count++
}
END {
    printf "\n================ SUMMARY ================\n"
    printf "Total clients: %d\n", total
    printf "Total measurements: %d\n", count
    printf "Missing measurements: %d\n", total - count

    if (count > 0) {
        printf "Minimum: %.6f ms\n", min
        printf "Maximum: %.6f ms\n", max
        printf "Average: %.6f ms\n", sum / count
    } else {
        print "No timing measurements found"
    }
}' "$output" >> "$output"

# Display summary
tail -n 8 "$output"