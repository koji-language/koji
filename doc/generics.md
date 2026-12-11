# Generics

A generic function or type works with values of any type. Its **type parameters** are written between brackets after its name, like the built-in `Option[T]` and `Result[T, E]`.

## Generic Functions

```koji
function first[T](items: T[]): Option[T] {
    if (items.length() == 0) {
        return None
    }

    return Some(items[0])
}

print(first([1, 2, 3])) // Some(1)
print(first(['a'])) // Some('a')
```

Type arguments are never written at the call: they come from the arguments, or from the type expected where the call is written.

```koji
function map[A, B](items: A[], f: (A) => B): B[] {
    mut result: B[] = []

    for item in items {
        result = result + [f(item)]
    }

    return result
}

print(map([1, 2, 3], (x: int) => `#${x}`)) // ['#1', '#2', '#3']

immut nothing: Option[int] = first([]) // T is int, from the expected type
```

A generic function can be used as a value where a function type is expected: the expected type gives its type arguments. Without one, its type arguments are not known, and it is an error:

```koji
immut firstInt: (int[]) => Option[int] = first // first[int]
immut g = first // Error! the type arguments of 'first' are not known here
```

## Generic Types

```koji
type Pair[A, B] = {
    first: A
    second: B
}

type Tree[T] = {
    Leaf
    Node(value: T, left: Tree[T], right: Tree[T])
}

immut pair: Pair[string, int] = { first: 'x', second: 2 }
immut tree: Tree[int] = Node(1, Leaf, Leaf)
```

Where a generic type is written, it needs its arguments: `Pair[string, int]`, not `Pair`. Aliases (`type Name = ...`) cannot have type parameters.

## Methods of Generic Types

The methods of a generic type see its type parameters, without repeating them:

```koji
function Pair.create(first: A, second: B): Pair[A, B] {
    return { first: first, second: second }
}

function Pair.swap(self): Pair[B, A] {
    return { first: self.second, second: self.first }
}

immut p = Pair.create(1, 'one') // a Pair[int, string]

print(p.swap().first) // one
```

A method can have type parameters of its own, after its name:

```koji
function Pair.mapFirst[C](self, f: (A) => C): Pair[C, B] {
    return { first: f(self.first), second: self.second }
}

print(p.mapFirst((n: int) => n * 10).first) // 10
```

## What a Type Parameter Can Do

Inside a generic function or type, a value of type `T` can be stored, passed, returned, put in lists and other values, and printed (`print`, interpolation, `display()`, `debug()`). It has no fields, and no operators except the comparisons its constraint allows.

To give a generic function any other behavior, pass it as a function, as `map` does with `f`.

## Constraints

A type parameter can require that its type supports comparisons, with `[T: constraint]`:

| Constraint | The type supports | Types |
| --- | --- | --- |
| `equatable` | `==`, `!=` and `in` | numbers, strings, booleans, and any type whose contents are equatable |
| `orderable` | also `<`, `<=`, `>` and `>=` | `int`, `decimal`, `float` and `string` |

```koji
function max[T: orderable](items: T[]): T {
    mut best = items[0]

    for item in items {
        if (item > best) {
            best = item
        }
    }

    return best
}

print(max([3, 1, 2])) // 3
print(max(['b', 'a'])) // b

max([ana, bia]) // Error! Person is not orderable, as 'max' requires
```

Types never declare what they support: the compiler decides from their structure. A shape, a sum type, a list, a map or a set is equatable when everything it holds is, so `type Point = { x: int, y: int }` is equatable. Functions and move-only values (files, types with `drop`) are not. A type of your own is never orderable; to sort or compare values of it, pass the comparison as a function.

Generic types can have constraints too: `type Set[T: equatable] = { ... }` only accepts equatable types (`Set[string]`, not `Set[(int) => int]`).

`orderable` includes `equatable`, so a type parameter never needs both. Without a constraint, `a == b` on two `T` values is an error that suggests the constraint to add.

Outside generic code, `==` follows the same rule: comparing functions or files is an error.

## Move-Only Values

A type parameter stands for values that can be copied: the code of `function keep[T](value: T)` may copy `value`, so `keep(f)` with a `File` (or a value of a type with `drop`) is an error. A parameter declared `[take T]` also accepts [move-only values](memory.md#move-only-values): in the generic code, `T` follows their rules, so a `T` is moved, never copied, whatever type it becomes.

```koji
import file

type Box[take T] = {
    value: T
}

function Box.unwrap(take self): T {
    return self.value // moves the value out of the box
}

immut f = file.open('notes.txt', file.Read)?
immut box: Box[file.File] = { value: f } // the file moves into the box
immut g = box.unwrap() // and out of it: 'box' cannot be used anymore

immut numbers: Box[int] = { value: 1 } // any type works
```

-   A `take T` parameter cannot have a constraint: a move-only value is neither equatable nor orderable.
-   A function receives a `T` by borrowing it, like any value: to keep or return it, the parameter is `take value: T`, and the method is `take self`.
-   Without `take`, `Box[file.File]` is an error that says so. The built-in `Option`, `Result` and lists accept move-only values, and so do the values of a `Map` (its keys are equatable); see [the rules](memory.md#rules) for what changes.
