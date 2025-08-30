@echo off
cd %USERPROFILE%
cd github-classroom\is-itmo-c-24\Прототип\
set "outputDir=tests\output"
del /Q "%outputDir%\*"
echo Все файлы из %outputDir% были удалены.