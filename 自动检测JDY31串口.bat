@echo off
chcp 65001 >nul
color 0A
echo.
echo ╔════════════════════════════════════════╗
echo ║     JDY-31 串口自动检测工具            ║
echo ╚════════════════════════════════════════╝
echo.
echo [步骤1] 检测可用COM口...
echo.

powershell -Command "& { $ports = [System.IO.Ports.SerialPort]::GetPortNames() | Sort-Object; if($ports.Count -eq 0) { Write-Host '  ❌ 未发现任何COM口' -ForegroundColor Red } else { Write-Host ('  ✓ 发现 ' + $ports.Count + ' 个COM口：') -ForegroundColor Green; $ports | ForEach-Object { Write-Host ('    - ' + $_) -ForegroundColor Cyan } } }"

echo.
echo [步骤2] 测试方法：
echo.
echo   1. 在WinForm中依次选择每个COM口
echo   2. 点击"连接"
echo   3. 观察JDY-31的LED灯：
echo.
echo      💡 LED从【闪烁】变为【常亮】= ✓ 找到了！
echo      💡 LED还在【闪烁】= ✗ 断开，试下一个
echo.
echo [步骤3] LED变常亮后：
echo.
echo   接收区应该看到：
echo     ABCDE
echo     Num1=111
echo     STM32 Heartbeat: 1
echo     STM32 Heartbeat: 2
echo     ...
echo.
echo ════════════════════════════════════════
echo.
pause
