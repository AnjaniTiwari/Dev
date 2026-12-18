@echo 

set "SESSION_ID=%RANDOM%"
set "SESSION_TEMP=%TEMP%\%SESSION_ID%"

mkdir "%SESSION_TEMP%"

set TEMP=%SESSION_TEMP%
ser TMP=%SESSION_TEMP%

start "" "D:\Delphi\CodeGear2009\RAD Studio\6.0\bin\bds.exe"

echo TEMP is now set to %TEMP%