# 构建项目
build:
    @echo "Building project..."
    g++ -std=c++17 -O2 -Wall -Wextra -Werror -s -I . str_random.cc -o out $(if [ "$(uname -s | grep -E 'MINGW|MSYS|CYGWIN')" ]; then echo "-lbcrypt"; fi)

# 清理构建产物
clean:
    @echo "Cleaning..."
    rm -f out
