@echo off
set /p "msg=commit msg: "
set /p "branch=branch: "

set /p "ays=you are pushing the commit "%msg%" on the branch %branch%. are you sure [y/n]:"

if "%ays%"=="y" (
    git add -A
    git commit -m "%msg%"
    git branch -M "%branch%"
    git remote add origin https://github.com/m-kh-dev/quark.git
    git push -u origin "%branch%"
)

