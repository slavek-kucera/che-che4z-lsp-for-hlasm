# HLASM overview

Traditional assemblers provide machine instructions. High-level assemblers add features found in high-level languages, such as control flow (`if`, `while`, and `for`) and callable macros.

IBM High Level Assembler (HLASM) includes these features and adds others described in this section.

This page describes HLASM language behavior. The project analyzer models source semantics for editor features; it does not invoke the IBM assembler or emit object files.

## Syntax

HLASM syntax resembles that of other assemblers. For historical reasons, it retains an 80-character line limit, reflecting punched-card format.

### Statement

A HLASM program consists of *statements* that produce compile-time and run-time code (see [Assembling]). Each statement has four fields separated by spaces; continuations let a statement span multiple lines (see \[Continuation\]). The fields are:

- **Name field** — Contains a symbol used in the program. This field is optional; when present, it must start at the begin column.

- **Instruction field** — Required; it contains the operation to process. It must not begin in the first column, which is reserved for the name field.

- **Operands field** — Follows the instruction field and contains comma-separated operands. Depending on the instruction, operands may be omitted, use apostrophe-delimited strings, or contain other character sequences.

- **Remark field** — Optional inline commentary. It follows the operands field or, when operands are omitted, the instruction field.

This example shows a statement containing all four fields:

```
    name    instruction     operands             remark
    .NOMOV       AGO     (&WH).L1,.L2,.L3     SEQUENTIAL BRANCH
```

### Symbols

Symbols represent a source location or value. They are defined in the name field and can then be referenced in the operand field. HLASM recognizes three symbol types, each with its own syntax rules:

- Ordinary symbol — contains up to 63 characters. It starts with a character from `a-z`, `A-Z`, `@`, `#`, `$`, or `_`.

    `REG11`

- Variable symbol — starts with `&`, followed by a letter and up to 61 alphanumeric characters.

    `&DB_VER`

- Sequence symbol — follows the variable-symbol rules but starts with `.` instead of `&`.

    `.NOMOV`

The meaning of each symbol is further described in the following sections.

### Continuations

Statements can exceed the 80-character line limit, so HLASM provides *continuations* to split them across lines.

The language defines four special columns:

- *Begin column* (default position: 1)

- *End column* (default position: 71)

- *Continuation column* (default position: 72)

- *Continue column* (default position: 16)

The begin column sets where a statement can start.

The end column marks the end of the statement. Text to its right is not part of the statement and can be used as a line sequence number (see \[fig01:line\]).

The continuation column marks a continued statement. Place any non-space character in this column; the rest of the statement starts at the continue column on the next line.

This example shows an operand that extends beyond column 72 (see \[lst:overflow\]):

        OP1                            REG12,REG07,REG04,REG00,REG01,REG11,Rx
                    EG02


Some instructions also support the *extended format*, which allows a continuation character before the line reaches the continuation column (see \[lst:extended\]):

              AIF   ('&VAR' FIND '~').A,     REMARK1                        x
                    ('&VAR'  EQ  'L').B,     REMARK2                        x
                    (T'&VAR  EQ  'U').C      REMARK3


<img src="img/line.png" alt="Description of line columns (source: HLASM Language Reference)." />

## Assembling

There are two types of processing:

- *conditional assembly (CA) processing*, which generates statements for ordinary assembly (see \[CA\_proc\])

- *ordinary assembly processing*, which handles *machine instructions* and *assembler instructions* (see \[mach\_instr\], \[asm\_instrs\])

### Ordinary assembly

Ordinary assembly processes machine and assembler instructions and assigns values to *ordinary symbols*. Together, these determine the program's run-time behavior.

#### Ordinary symbols

An *ordinary symbol* is a named run-time constant. It is defined by placing its name in the name field of a statement with an assembler instruction. Each ordinary symbol can be defined only once, and its value is constant. There are two types:

- An *absolute symbol*, which has an integral value.

- A *relocatable symbol*, which represents an address in the resulting object code. A relocatable symbol can also be defined by writing the ordinary symbol name into the name field of a statement along with a machine instruction name. The symbol then denotes the address of the given instruction.

In addition to symbol value, ordinary symbols also contain a set of *attributes*. The most common attributes are *type* and *length*.

#### Machine instructions

*Machine instructions* represent the processor instructions executed at run time. As in other assemblers, they are translated into opcodes and their operands are processed. HLASM operands can also be expressions that use ordinary symbols and integer or address arithmetic.

#### Assembler instructions

HLASM also provides *assembler instructions*, called *directives* in some systems. They direct the assembler to perform actions rather than emit opcodes. For example, they can generate run-time data constants, define ordinary symbols, organize object code, and affect assembler behavior.

Examples include:

- `ICTL` changes the line-column settings, such as moving the begin column to column 2.

- `DC` and `DS` reserve object-code space for data described by *data-definition* operands, such as floating-point values, character arrays, and addresses.

- `EQU` defines ordinary symbols.

- `COPY` inserts text from a specified file, called a *copy member*, in place of the instruction. The assembler is given the library path before assembly begins. This is similar to the C preprocessor's `#include` directive.

- `CSECT` defines or resumes an executable control section and establishes a base for relative addressing. The section can contain machine instructions and data.

<!-- -->

    CL8'ABC'
        C is type of data definition - array of characters
        L8 specifies length - 8 bytes
        'ABC' is nominal value of the data definition
        CL8'ABC' would assemble 8 bytes, first three of which would be EBCDIC
                 representations of letters A, B and C

    5AY(A+4,B)
        5 is duplication factor - the nominal value will be repeated 5 times
        A is type - address
        Y is type extension - it modifies the length of the address
        (A+4,B) is nominal value - comma separated expressions that will
                be assembled as addresses
        5AY(A+4,B) would assemble total of 20 bytes, first 2 bytes is value
                   of expression A+4, then B and then 4 more copies of the same


#### Resolution of ordinary symbols

Assembler instructions and ordinary symbols must be resolved before the assembler can produce the object file. Forward references can make this process complex. In the example below, the first `DS` length cannot be determined until `LEN` is defined. The second `DS` length depends on `SIZE`. This also leaves the relocatable symbols `ADDR` and `HERE` unknown because the sizes of preceding statements are not yet known.

```
           DS    CL(LEN)
ADDR       DS    CL(SIZE)

HERE       DS    0C
LEN        EQU   HERE-ADDR
SIZE       EQU   1

```

`LEN` is defined as the difference between `HERE` and `ADDR`, but it cannot be evaluated until `SIZE` determines the length of the second `DS`. Once `SIZE` is resolved, the assembler can resolve `LEN` and then the length of the first `DS`.

The resulting dependency graph can be deep and complex, but it must not contain cycles: a symbol cannot depend on itself, directly or indirectly.

### Object file layout

Ordinary assembly produces an object module. This section describes how its control sections relate to addresses.

#### Sections

An object module contains control sections, such as those defined by `CSECT` or `RSECT`. `DSECT` defines a dummy section for describing storage layouts and contributes no bytes to the object module. Later processing assigns absolute positions to relocatable control sections, so relocatable symbols are defined relative to their section.

#### Location counter

When the assembler processes a machine instruction, it writes the opcode to the *next available address*. Each section tracks this address with a *location counter*.

The user may define additional location counters and switch between them to choose the next address for code generation. Exactly one location counter is active at a time; it determines where the next machine instruction is generated.

The assembler associates generated instructions and data with their control section and location counter. Later processing assigns absolute addresses to relocatable sections, while symbols remain defined relative to their sections.

The `ORG` instruction can reposition the location counter subject to assembler rules. It can move the counter forward or backward, and an empty first operand can select the next available location. Moving backward can cause later generated storage to overlap previously described storage.

### Conditional assembly

Conditional assembly (CA) is a macro language built into HLASM.

CA instructions define *variable symbols*, which can alter statements, and *macros*, which are reusable pieces of code with parameters. CA processing changes the source text and selects which statements are processed next.

#### Variable symbols

Variable symbols act as compile-time variables. Statements that contain them are called *model statements*.

During CA, variable symbols are replaced with their values to create statements for ordinary assembly. For example, a variable symbol in the operation field can generate an instruction through substitution.

Variable symbols also have a type: integer, boolean, or string. CA instructions use these types in conditional branching.

#### Sequence symbols

A sequence symbol supports compile-time branching. When it appears in a statement's name field, branching instructions can use it as a label and jump to that statement, changing which code is generated next.

#### CA instructions

CA instructions do not produce object code. They select which statements the assembler processes next.

For example, CA supports conditional and unconditional branching. Its built-in unary and binary operations on variable symbols allow complex conditions and let users change the sequence of instructions assembled into a program.

Other CA instructions define local or global variable symbols and assign or update their values.

#### Macros

A *macro* has a *name*, *input parameters*, and a *body* made up of statements. When called, its body is processed. Macro calls can be nested or recursive. A macro body can contain CA instructions or statements that generate another macro definition. Variable symbols let users create task-specific macros.

#### Description of a HLASM code example

The following example illustrates the processing described in this section (see \[lst:example\]).

Lines `01-04` define a macro named `GEN_LABEL`. Its parameter `NAME` is used by its only instruction to assign the current address to a label.

Line `06` uses the `COPY` instruction to include the `REGS` file.

Line `08` starts an executable section named `TEST`.

On line `09`, the variable symbol `VAR` receives the length attribute of `DOUBLE`, which is defined later. The assembler looks up that definition to evaluate the conditional-assembly expression. Line `10` uses the branching instruction `AIF`; if `VAR` equals 4, processing skips the text between `AIF` and `.END` and continues at line `18`, where `.END` is defined.

Lines `12-13` show machine instructions assembled directly into object code. Lines `11` and `14` show macro calls.

On line `15`, `LEN` is assigned the difference between two addresses, making it an absolute ordinary symbol. This value is used to generate character data.

The `DC` instruction on line `17` creates a double value and assigns its address to the ordinary symbol `DOUBLE`. The constant also has length, type, and other attributes.

`ANOP` is an empty assembler action that defines `.END`. Line `19` ends the program's assembly.

    name        operation   operands


``` numberLines
            MACRO
&NAME       GEN_LABEL
&NAME       EQU         *
            MEND

            COPY        REGS

TEST        CSECT
&VAR        SETA        L'DOUBLE
            AIF         (&VAR EQ 4).END
LBL1        GEN_LABEL
            LR          3,2
            SR          2,3
LBL2        GEN_LABEL
LEN         EQU         LBL2-LBL1
            DC          (LEN)C'HELLO'
DOUBLE      DC          H'-3.729'
.END        ANOP
            END

```

CA may resemble text preprocessing, but it is integrated with ordinary processing. It lets the assembler collect information about processed statements, use ordinary-assembly values in conditional branches, and look up constants defined later in the source. Ordinary-assembly instruction names can also be aliased during CA processing.

CA processing uses variables to store compile-time values and instructions for conditional branching. It is Turing-complete while still being evaluated at compile time.

## HLASM source structure

The entry source file that generates the object code is called an *open-code* file. Its in-file dependencies can include:

- External macro definitions

- Copy members

External macro definitions and COPY members do not generate object code directly. They provide statement sequences included at specific points in open code.
