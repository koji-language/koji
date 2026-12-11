# Control Flow

## Conditional

### if / else

Executes a block of code conditionally.

```koji
if (age > 18) {
    print('Adult')
} else {
    print('Minor')
}
```

`if` can also be used as an expression. It then needs an `else`, and both branches must have the same type:

```koji
immut label: string = if (age > 18) { 'Adult' } else { 'Minor' }

print(label)
```

Koji has no `else if`. For more than two branches, use a [`match` with guards](#guards).

## Loop

### `for` Loop

The `for` loop runs a block once for each item of a list, each character (`char`) of a string, each key of a `Map`, or each item of a `Set`.

#### Counting with `range`

`range(start, end)` gives the integers from `start` up to, but not including, `end` (see [`range`](builtin-functions.md#range) for the other forms):

```koji
range(0, 5) // [0, 1, 2, 3, 4]
```

#### Basic Syntax

```koji
for i in range(0, 10) {
    print(i)
}

// or simply

for i in range(10) {
    print(i)
}
```

This prints numbers from 0 to 9.

#### Going Through a List

```koji
immut names: string[] = ['Anna', 'Claire', 'Leon']

// By index
for i in range(0, names.length()) {
    print(names[i])
}

// Direct iteration
for name in names {
    print(name)
}
```

#### The Loop Variable

The loop variable is `immut`: assigning to it, or changing its contents, is an error. With `for mut`, it can be changed, but it is a copy: the list does not change.

```koji
for name in names {
    name = name.upper() // Error! cannot modify 'name': the 'for' variable is immut (use 'for mut' to change it)
}

mut rows = [[1, 2], [3, 4]]

for mut row in rows {
    row[0] = 0

    print(row) // [0, 2], then [0, 4]
}

print(rows) // [[1, 2], [3, 4]]
```

The variable must be read (see [Variable Types](variable-types.md#variables-must-be-read)): write `for _ in` when only the number of rounds matters. A `for mut` variable that is changed but never read is an error, since the change would be lost; to change the items of the list, go by index:

```koji
type Point = { x: int, y: int }

mut points: Point[] = [{ x: 1, y: 2 }]

for mut point in points {
    point.x = 0 // Error! 'point' is changed but never read: 'for mut' changes a copy of each item, not the list
}

for i in range(points.length()) {
    points[i].x = 0
}
```

### `while` Loop

Repeats a block of code while a condition is true.

```koji
while (count < 5) {
    print(count)

    count += 1
}
```

A `while (true)` with no `break` of its own never ends (only a `return` or a panic leaves it), so a function can end with one, with no `return` after it:

```koji
function firstSquareAbove(limit: int): int {
    mut n = 0

    while (true) {
        if (n * n > limit) { return n }

        n += 1
    }
}
```

### `break` and `continue`

-   `break`: exits the current loop immediately.

```koji
for i in range(0, 10) {
    if (i == 5) {
        break
    }

    print(i)
}
// Prints: 0, 1, 2, 3, 4

break // Error! break can only be used inside a loop
```

-   `continue`: skips to the next iteration.

```koji
for i in range(0, 10) {
    if (i % 2 == 0) {
        continue
    }

    print(i)
}
// Prints: 1, 3, 5, 7, 9

continue // Error! continue can only be used inside a loop
```

## Match Expression

The `match` expression allows you to compare a value against multiple patterns.

```koji
match (result) {
	Ok(value) => print(`Value: ${value}`)
	Err(error) => print(`Error: ${error}`)
}
```

Each arm has the form `pattern => expression`. Arms are tried in order, and the first one that matches runs; it never runs into the next one, so there is no `fallthrough` (nor `default`: the wildcard `_` below takes its place). Patterns can match variants, take their fields apart (`Ok(value)`), and be nested (`Err(NotFound(path))`). The variables bound by a pattern (`value`, `error`) are `immut`.

```koji
match (user) {
	Admin(name) => print(`Admin: ${name}`)
	Guest => print('Guest user')
}
```

A `match` is exhaustive: it must handle every possible variant, unless a wildcard (`_`) is used:

```koji
match (option) {
	Some(value) => print(value)
	_ => print('No value')
}
```

A `match` is also an expression, so its value can be assigned to a variable:

```koji
immut label: string = match (result) {
    Ok(value) => `Value: ${value}`
    Err(error) => `Error: ${error}`
}
```

All arms must evaluate to the same type, which becomes the type of the expression.

```koji
immut label: int = match (result) {
    Ok(value) => `Value: ${value}` // Error! string is not int
    Err(error) => `Error: ${error}`
}
```

### Guards

A guard, `if (condition)` after a pattern, makes the arm match only when the condition is true. `match` with guards replaces both `else if` chains and `switch` / `case` statements:

```koji
immut age: int = 14

immut label: string = match (age) {
    x if (x > 18) => 'Adult'
    x if (x > 12) => 'Teen'
    _             => 'Minor'
}

print(label) // Teen
```
