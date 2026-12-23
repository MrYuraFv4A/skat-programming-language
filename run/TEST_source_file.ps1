gcc test/TEST_source_file.c *.h lib/* -Wall -Wextra -o output/TEST_source_file
./output/TEST_source_file.exe "test/code.uivc"
echo "Program ended with code $LASTEXITCODE"