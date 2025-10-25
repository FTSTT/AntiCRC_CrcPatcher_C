# AntiCRC CRC Patcher (Pure C)

> **作者：aCr/UpK** · **许可证：Apache-2.0** · © 2025 AntiCRC Project Contributors  
> **说明**：本项目在开发过程中**使用了 AI 协助**。

- 纯 C、无额外 DLL/so 依赖（仅 CRT）
- Win98 及以上可用（VC6 / 经典 MinGW 静态）；Linux/macOS 同样可构建
- 支持就地修补或 `--out <newfile>` 输出；自动生成带时间戳的备份（就地修补）
- 无参数：Windows 下（**资源管理器双击**或**无控制台**）弹出 MessageBox 显示中/英文 Usage；控制台/非 Windows 仅打印

## 构建
### VC6（Win98 友好）
```
nmake /f msvc6\AntiCRC_CrcPatcher_C.mak
```

### MinGW（静态，无额外 DLL） / Linux / macOS
```
cd posix
make
# Windows MinGW 静态：
make CFLAGS="-O2 -static -static-libgcc"
```

### CMake
```
cmake -S . -B build
cmake --build build --config Release
```

## 用法
```
AntiCRC_CrcPatcher_C --file <path> --target <hex8> [--offset <int>] [--out <newfile>] [--dry-run] [--quiet]
```

- 未指定 `--offset`：在文件末尾**追加 4 字节**后修补  
- 正数/0：从头（0-based）；负数：从尾（`-4` 即最后 4 字节）  
- `--out`：输出到新文件（不覆盖已存在文件），**不创建备份**  
- `--dry-run`：只演示，不落盘（不创建备份）

## 许可
- Apache-2.0（需保留 LICENSE / NOTICE / 文件头注记）