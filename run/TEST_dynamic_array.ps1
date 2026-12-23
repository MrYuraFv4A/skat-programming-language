gcc test/TEST_dynamic_array.c token.c *.h lib/* -Wall -Wextra -o output/TEST_dynamic_array
./output/TEST_dynamic_array.exe
echo "Program ended with code $LASTEXITCODE"