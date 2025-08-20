@echo off
setlocal enableDelayedExpansion


:: Define the project root and build directory
set "CLEAN=false"
set "BUILD=true"
set "RUN=true"
set "PROJECT_ROOT=."
set "BUILD_DIR=%PROJECT_ROOT%\build"
set "APP_NAME=ECSEngine"

echo "%1"
:PARSE_ARGS
if "%1" == "" ( 
	goto :START_PROCESS 
)
echo "%1"=="clean"
if /I "%1" == "clean" (
	set "CLEAN=true"
)
if /I "%1" == "build" (
	set "RUN=false"
)
if /I "%1" == "run" (
	set "CLEAN=false"
	set "BUILD=false"
	set "RUN=true"
)
echo shifting
shift
goto :PARSE_ARGS

:START_PROCESS

echo ====================================
echo Starting Build and Run Process
echo ====================================
echo.

:: --- Step 1: Cleanprevious build artifacts (optional but good practice) ---
if "%CLEAN%"=="true" (
	echo Cleaning build directory...
	if exist "%BUILD_DIR%\" (
	    rmdir /s /q "%BUILD_DIR%"
		if exist "%BUILD_DIR%\" (
			echo ERROR: Failed to remove build directory. Please close any open files or processes.
			goto :error_exit
		)
		echo Cleaned.
	) else (
       echo Build directory does not exist, no cleaning needed.
	)
	mkdir "%BUILD_DIR%"
	if not exist "%BUILD_DIR%\" (
       echo ERROR: Failed to create build directory.
       goto :error_exit
	)
	echo .
)else (
	echo Checking and building build directory...
	if not exist "%BUILD_DIR%\" mkdir "%BUILD_DIR%"
	if not exist "%BUILD_DIR%\" (
	   echo ERROR: Failed to create build directory.
	   goto :error_exit
	)
)


:: --- Step 2: Configure CMake ---
if /I "%BUILD%"=="true" (
	echo Configuring CMake...
	pushd "%BUILD_DIR%"
	cmake .. -G "Ninja"  
	if !errorlevel! neq 0 (
		echo ERROR: CMake configuration failed.
		echo Please ensure you are running this .bat file from a "Developer Command Prompt for VS" or that your C++ compiler is in your PATH.
		popd
		goto :error_exit
	)
	popd
	echo CMake configuration complete.
	echo.

	:: --- Step 3: Build with Ninja ---
	echo Building with Ninja...
	pushd "%BUILD_DIR%"
	ninja
	if !errorlevel! neq 0 (
		echo ERROR: Ninja build failed.
		popd
		goto :error_exit
	)
	popd
	echo Build Done!
	echo.
)

:: --- Step 4: Run the Application ---
if /I "%RUN%"=="true" (
	echo Running app: %APP_NAME%.exe
	set "EXECUTABLE_PATH=%BUILD_DIR%\%APP_NAME%.exe"

	if not exist "!EXECUTABLE_PATH!" (
		echo ERROR: Executable not found at "!EXECUTABLE_PATH!".
		goto :error_exit
	)

	"!EXECUTABLE_PATH!"
	if !errorlevel! neq 0 (
		echo ERROR: Application '%APP_NAME%.exe' exited with an error.
	)
	echo.
)

:PROCESS_FINISHED
echo ====================================
echo Process Finished
echo ====================================
goto :eof

:error_exit
echo.
echo ====================================
echo BUILD/RUN FAILED
echo ====================================
pause
endlocal
exit /b 1
