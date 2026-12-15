mkdir -p timings/sequential

for i in {1..100}; do
    ./build/sender "Hello from client $i!" \
        > "timings/sequential/client_$i.txt" 2>&1 &
done

wait