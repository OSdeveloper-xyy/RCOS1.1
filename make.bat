REM This is a batch script for compiling OpenFerainOS, and the final results are presented in the Image folder.
mkdir Image
REM This is the step of reading compilation options.
set "NASM=" 
for /f "skip=2 delims=" %%a in (Option\Compilation_options.Inf) do (
    set "NASM=%%a"
    goto :got_opt1
)
:got_opt1
set "GCC=" 
for /f "skip=4 delims=" %%a in (Option\Compilation_options.Inf) do (
    set "GCC=%%a"
    goto :got_opt2
)
:got_opt2
set "OBJ=" 
for /f "skip=5 delims=" %%a in (Option\Compilation_options.Inf) do (
    set "OBJ=%%a"
    goto :got_opt3
)
:got_opt3
REM This is the source file compilation stage.
%NASM% Sources\Boot\setup.asm -o Image\setup.bin
%NASM% Sources\Boot\16T32.asm -o Image\16T32.bin
%NASM% Sources\Kernel\KERNEL.asm -o Image\KERNEL.bin
%GCC%Sources\Kernel\linker.ld Sources\Kernel\KERNEL.c -o Image\KERNEL.elf
%OBJ% Image\KERNEL.elf Image\KERNEL.bin
%GCC%Option\linker.ld Sources\Application\cmd.c -o Image\cmd.elf
%OBJ% Image\cmd.elf Image\cmd.bin
REM This is the mirror stitching step.
copy /b Image\setup.bin + Image\16T32.bin + Image\KERNEL.bin + Image\cmd.bin Image\OpenFerainOS26.0.img
REM This is the deletion step.
del Image\cmd.elf
del Image\KERNEL.elf
del Image\setup.bin
del Image\16T32.bin
del Image\KERNEL.bin
del Image\cmd.bin

pause
exit