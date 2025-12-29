# GuuBasic BASIC Language Reference

## Implemented and Tested Keywords

### Core Keywords
- **PRINT** - Display text and variables to console
  - `PRINT "Hello World"`
  - `PRINT "Value:", X`
  - `PRINT X, Y, Z`

- **LET** - Assign values to variables
  - `LET X = 42`
  - `LET NAME = "GuuBasic"`
  - `LET Y = X + 10`

- **INPUT** - Read user input (interactive)
  - `INPUT X`
  - `INPUT "Enter name:", NAME`

- **END** - Terminate program execution
  - `END`

### Control Flow Keywords
- **IF/THEN/ELSE** - Conditional execution
  - `IF X = 5 THEN PRINT "Five"`
  - `IF X > 10 THEN PRINT "Big" ELSE PRINT "Small"`

- **FOR/TO/NEXT** - Loop with counter
  - `FOR I = 1 TO 10`
  - `PRINT I`
  - `NEXT I`

- **WHILE/WEND** - Loop with condition
  - `WHILE X < 100`
  - `LET X = X + 1`
  - `WEND`

- **GOTO** - Jump to line number
  - `GOTO 100`

- **GOSUB/RETURN** - Subroutine call and return
  - `GOSUB 1000`
  - `RETURN`

### Graphics Keywords
- **SCREEN** - Set display mode
  - `SCREEN 0` (text mode)
  - `SCREEN 1` (graphics mode)

- **CLS** - Clear screen
  - `CLS`

- **PSET** - Set pixel
  - `PSET (100,100),255`

- **LINE** - Draw line
  - `LINE (0,0)-(200,200),65535`

- **LOCATE** - Position cursor
  - `LOCATE 10, 20`

### Expression Evaluation
- **Arithmetic operators**: `+`, `-`, `*`, `/`
- **Comparison operators**: `=`, `<`, `>`, `<=`, `>=`
- **Variable references**: Numbers and strings
- **Parentheses**: For grouping expressions

### Variable Types
- **Numbers**: Integer and floating-point values
- **Strings**: Text enclosed in quotes

## Test Results
All keywords have been successfully tested and validated:
✅ PRINT - Working correctly
✅ LET - Working correctly  
✅ IF/THEN/ELSE - Working correctly
✅ FOR/TO/NEXT - Working correctly
✅ WHILE/WEND - Working correctly
✅ GOTO - Working correctly
✅ GOSUB/RETURN - Working correctly
✅ SCREEN/CLS/PSET/LINE - Working correctly
✅ LOCATE - Working correctly
✅ Expression evaluation - Working correctly

## Usage Examples
See the comprehensive test program in `tests/comprehensive_test.bas` for complete examples of all keywords in action.
