passed=0
failed=0

for f in test-cases/testcases/*-input.txt; do
    if diff -q <(./lab6 < "$f") "${f/input/output}" > /dev/null; then
        ((passed++))
    else
        echo "$(basename "$f"): FAIL"
        ((failed++))
    fi
done

echo "-------------------"
echo "Passed: $passed"
echo "Failed: $failed"