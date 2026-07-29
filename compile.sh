clang++ -std=c++17 -Wall -o MyGit main.cpp

if [ $? -eq 0 ]; then
    echo "Compilation Successful"
    echo "Run with ./MyGit"
else
    echo "Compilation failed"
fi