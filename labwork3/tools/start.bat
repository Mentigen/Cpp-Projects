@echo off
cd %USERPROFILE%
cd github-classroom\is-itmo-c-24\Прототип

if not exist "build" mkdir build
cd build

cmake ..
cmake --build .

set /p f="Введите значение параметра freq: "
set /p m="Введите значение параметра max-iter: "
set /p o="Введите значение параметра output: "
set /p i="Введите значение параметра input: "

cd bin

labwork3.exe -f %f% -m %m% -o ../../%o% -i ../../%i%

cd ..\..\tools