gcc *.c *.h lib/* -Wall -Wextra -o output/prog
./output/prog.exe "test/code.uivc"
echo "Program ended with code $LASTEXITCODE"