# GuuBasic - Minimalist BASIC IDE, Interpreter & Debugger

GuuBasic is a complete BASIC programming environment that provides an IDE, interpreter, and debugger with Hardware Abstraction Layer (HAL) integration. It supports both text-based console mode and graphics mode, similar to classic GWBasic.

## Features

### Core Features
- **Text-based Console Mode**: Default ANSI terminal-based interface
- **Graphics Mode**: Memory-based graphics with pixel manipulation
- **Hardware Abstraction Layer (HAL)**: Portable interface for different platforms
- **Integrated Debugger**: Breakpoints, stepping, and program inspection
- **File Operations**: Load and save BASIC programs

### BASIC Language Support
- **Variables**: Numeric and string variables
- **Control Flow**: IF/THEN/ELSE, FOR/TO/NEXT, WHILE/WEND
- **I/O Operations**: PRINT, INPUT
- **Graphics Commands**: SCREEN, PSET, LINE, CIRCLE, CLS
- **Program Control**: RUN, LIST, NEW, LOAD, SAVE, END

### HAL Drivers
- **Console Driver**: ANSI terminal support with cursor control and colors
- **Graphics Driver**: Memory-based framebuffer with drawing primitives

## Building GuuBasic

### Prerequisites
- GCC compiler
- Make build system
- Linux/Unix environment with terminal support

### Compilation
```bash
# Build the project
make

# Build with debug symbols
make debug

# Build optimized release
make release

# Create example programs
make examples
```

### Installation
```bash
# Install to system (requires sudo)
make install

# Uninstall from system
make uninstall
```

## Usage

### Starting GuuBasic
```bash
# Start with empty program
./build/guubasic

# Load a program file on startup
./build/guubasic examples/hello.bas

# Show help
./build/guubasic --help
```

### IDE Commands
- **RUN** - Execute the current program
- **LIST** - Display the current program
- **NEW** - Clear the current program
- **LOAD <file>** - Load a program from file
- **SAVE <file>** - Save the current program to file
- **DEBUG** - Start debugging mode
- **HELP** - Show detailed help
- **EXIT** - Exit GuuBasic

### Keyboard Shortcuts
- **F5** - Run program
- **F9** - Debug mode / Step in debug mode
- **ESC** - Exit current mode

## BASIC Language Reference

### Variables
```basic
10 LET A = 42
20 LET NAME = "GuuBasic"
30 PRINT A, NAME
```

### Input/Output
```basic
10 PRINT "What is your name?"
20 INPUT NAME
30 PRINT "Hello, "; NAME
```

### Graphics Mode
```basic
10 SCREEN 1          ' Switch to graphics mode
20 CLS               ' Clear screen
30 PSET (100,100),255    ' Set pixel at (100,100) to white
40 LINE (0,0)-(200,200),65535  ' Draw line from (0,0) to (200,200)
```

### Program Control
```basic
10 FOR I = 1 TO 10
20   PRINT "Count: "; I
30 NEXT I
40 END
```

## Architecture

### HAL (Hardware Abstraction Layer)
The HAL provides a clean interface between the BASIC interpreter and platform-specific functionality:

- **Console Driver**: Text display, keyboard input, cursor control
- **Graphics Driver**: Pixel operations, drawing primitives, display modes

### Components
- **`hal.h/hal.c`** - HAL interface and management
- **`console_driver.c`** - ANSI terminal console implementation
- **`graphics_driver.c`** - Memory-based graphics implementation
- **`basic.h/basic.c`** - BASIC interpreter and tokenizer
- **`editor.h/editor.c`** - IDE and user interface
- **`main.c`** - Main program and initialization

## Example Programs

### Hello World (`examples/hello.bas`)
```basic
10 PRINT "Hello, World!"
20 PRINT "Welcome to GuuBasic"
30 END
```

### Graphics Demo (`examples/graphics.bas`)
```basic
10 SCREEN 1
20 CLS
30 PSET (100,100),255
40 LINE (50,50)-(200,150),65535
50 PRINT "Graphics Demo"
60 END
```

### Interactive Input (`examples/input.bas`)
```basic
10 PRINT "What is your name?"
20 INPUT NAME
30 PRINT "Hello, "; NAME
40 END
```

## Development

### Project Structure
```
guubasic/
├── include/          # Header files
│   ├── hal.h        # HAL interface
│   ├── basic.h      # BASIC interpreter
│   └── editor.h     # IDE interface
├── src/             # Source files
│   ├── main.c       # Main program
│   ├── hal.c        # HAL implementation
│   ├── console_driver.c  # Console driver
│   ├── graphics_driver.c # Graphics driver
│   ├── basic.c      # BASIC interpreter
│   └── editor.c     # IDE implementation
├── build/           # Build output
├── examples/        # Example programs
└── makefile         # Build system
```

### Adding New BASIC Commands
1. Add keyword to `keyword_t` enum in `basic.h`
2. Add keyword string to lookup table in `basic.c`
3. Implement command function in `basic.c`
4. Add case to `basic_execute_tokens()` switch statement

### Adding New HAL Drivers
1. Implement driver interface functions
2. Create driver registration function
3. Register driver in `hal_initialize()`

## License

This project is provided as-is for educational and development purposes.

## Contributing

Contributions are welcome! Please ensure code follows the existing style and includes appropriate documentation.
