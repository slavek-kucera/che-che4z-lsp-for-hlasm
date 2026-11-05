# Expressions

HLASM has two expression types: conditional-assembly (CA) expressions and machine expressions. CA expressions are evaluated during conditional assembly; machine expressions are used by assembler and machine instructions.

## CA expressions

CA expressions support unary and binary operators, functions, variables, and literals. Each expression has one of three types: arithmetic, logical, or character. The implementation uses these classes:

- `ca_expression` is the abstract base class.
- `ca_unary_operator` and `ca_binary_operator` are base classes for unary and binary operators, including operators such as `NOT` and `SLL`.
- `ca_function`, `ca_constant`, `ca_string`, `ca_symbol`, `ca_symbol_attribute`, and `ca_var_sym` represent expression terms.
- `ca_expr_list` stores parsed terms until their roles are clear, then builds an expression tree. This is needed when a token can be either an operator or an ordinary symbol, as in the example below.
- `ca_arithmetic_policy`, `ca_binary_policy`, and `ca_character_policy` provide operator precedence, supported functions, operand types, and function parameter information for each expression type.
- `ebcdic_encoding` provides EBCDIC and UTF-8 conversion helpers.

<img src="img/ebcdic.png" alt="EBCDIC character encoding layout." />

Examples of CA expression terms:

| Class | Example |
| --- | --- |
| `ca_function` | `FIND('abc','d')`, `DCLEN('abcd')` |
| `ca_constant` | `42`, `C'A'` |
| `ca_string` | `'abc'`, `'**findme**'(3,*)` |
| `ca_symbol` | `R1` |
| `ca_symbol_attribute` | `L'DC_HALF`, `T'&VAR` |
| `ca_var_sym` | `&VAR`, `&VAR(1,2,3)` |

In the example below, `AND` can be read as either an operator or a symbol:

```hlasm
         AND    EQU   1
                AIF   (NOT AND AND AND).LAB
```

### Resolving and evaluating CA expressions

Before evaluation, `resolve_expression_tree` checks operand counts and types. `ca_expr_list` builds the expression tree from the parsed terms. Evaluation uses `expressions::evaluation_context`, which provides `hlasm_ctx`, `lib_info`, and the diagnostic consumer needed to resolve symbols and values.

Before processing certain statements, a statement provider scans labels, operand concatenations, and CA operands for undefined symbols that need attribute lookahead. It collects and deduplicates the references, then starts lookahead for that set. This lets the analyzer search subsequent source for the needed definitions before interpreting the statement.

## Machine expressions

Machine expressions use an infix expression tree. The `machine_expression` base class represents an operator or term. Binary operators hold left and right operands; term classes represent leaf values. These include:

- `mach_expr_constant` for numeric values, including self-defining terms parsed into numbers.
- `mach_expr_literal` for literal data definitions, such as `=C'ABC'`.
- `mach_expr_symbol` for ordinary symbols.
- `mach_expr_data_attr` and `mach_expr_data_attr_literal` for attributes of symbols and literals, such as `L'SYM`.
- `mach_expr_location_counter` for the location-counter term `*`.

<img src="img/mach_expr_example.svg" alt="Example representation of the machine expression (A-4)+L'B." />

Machine expressions are evaluated recursively. A symbol value may depend on a definition elsewhere in the source, and a result can be absolute or relocatable. See [[HLASM context tables#Symbol dependencies]] for symbol resolution.
