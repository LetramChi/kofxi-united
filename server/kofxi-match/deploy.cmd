@echo off
setlocal
cd /d "%~dp0"
title Deploy kofxi-match to Cloudflare

where node >nul 2>nul
if errorlevel 1 (
  echo Node.js is not installed. Get the Windows Installer of the LTS version from https://nodejs.org
  pause
  exit /b 1
)

echo [1/3] Cloudflare's tools (only the first time is long)...
call npm ci --no-fund --no-audit
if errorlevel 1 goto fail

echo.
echo [2/3] Signing in to Cloudflare. If the browser opens, go in with your account and press "Allow".
call npx wrangler whoami | find /i "You are logged in" >nul
if errorlevel 1 goto signin

:account
echo.
call npx wrangler whoami
echo.
echo It goes to the account above. With another account it is ANOTHER server, and the game does not ask it.
choice /c YN /m "Is it the right account"
if errorlevel 2 goto change
if errorlevel 1 goto deploy
goto fail

:change
call npx wrangler logout
echo.
echo The browser opens now. If it goes in by itself with the wrong account, sign out in https://dash.cloudflare.com and run this again.

:signin
call npx wrangler login
if errorlevel 1 goto fail
goto account

:deploy

echo.
echo [3/3] Deploying...
echo If it asks for a workers.dev subdomain, write a short name. It is for the whole account.
call npx wrangler deploy
if errorlevel 1 goto fail

echo.
echo Done. Its address is the https://....workers.dev above. Open it with /v1/ping at the end: it has to say ok=1
echo The game asks https://kofxi-match.kofxi.workers.dev: the address above has to be that one.
pause
exit /b 0

:fail
echo.
echo It did not work. The reason is above.
pause
exit /b 1
