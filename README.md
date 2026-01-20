# REST-API-tester-C
A C-based console application for testing REST APIs.

## Compiling
You must link libcurl with the compiler. For the following instruction, the compiler used is `gcc`.

### Windows

1. Use the following command to compile the code:
    ```
    gcc -I"curl-8.17.0_4-win64-mingw/include" -Wall -c file_io.c -o file_io.o
    gcc main.c file_io.o -o rest-api-tester.exe -I"curl-8.17.0_4-win64-mingw\include" -L"curl-8.17.0_4-win64-mingw\lib" -lcurl
    ```
2. Make sure the `libcurl-x64.dll` file is in the same directory where the compiled `rest-api-tester.exe` is located.
    - If you don't see the `libcurl-x64.dll`, you can find it in the `curl-8.17.0_4-win64-mingw\bin` folder. Copy it to the directory containing the executable.
3. Run the application!

### Linux

1. Install `libcurl` development package for your Linux distribution.
    - For example, on Debian-based systems, you can run:
    ```
    sudo apt-get install libcurl4-openssl-dev
    ```
2. Use the following command to compile the code:
    ```
    gcc main.c -o rest-api-tester -lcurl
    ```
3. Run the application!