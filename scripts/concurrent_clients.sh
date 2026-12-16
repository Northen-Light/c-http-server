#!/bin/bash

rm -rf timings/sequential
mkdir -p timings/sequential

message="There are many variations of passages of Lorem Ipsum available, but the majority have suffered alteration in some form, by injected humour, or randomised words which don't look even slightly believable. If you are going to use a passage of Lorem Ipsum, you need to be sure there isn't anything embarrassing hidden in the middle of text. All the Lorem Ipsum generators on the Internet tend to repeat predefined chunks as necessary, making this the first true generator on the Internet. It uses a dictionary of over 200 Latin words, combined with a handful of model sentence structures, to generate Lorem Ipsum which looks reasonable. The generated Lorem Ipsum is therefore always free from repetition, injected humour, or non-characteristic words etc.There are many variations of passages of Lorem Ipsum available, but the majority have suffered alteration in some form, by injected humour, or randomised words which don't look even slightly believable. If you are going to use a passage of Lorem Ipsum, you need to be sure there isn't anything embarrassing hidden in the middle of text."

count=10000
output="timings/sequential/results.txt"

# Launch concurrent clients
for ((i=1; i<=count; i++)); do
    (
        result=$(./build/sender "Hello from client $i! $message" 2>&1)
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