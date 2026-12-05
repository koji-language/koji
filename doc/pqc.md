# PQC

The `pqc/*` modules are the start of post-quantum cryptography primitives written in Koji. They
are implemented in Koji, with no external cryptographic library.

Current status: foundation only. This is not a complete PQC suite and it has no independent
security certification.

## Modules

- `pqc/bytes`: byte comparison and clearing helpers.
- `pqc/encoding`: hexadecimal encoding and decoding.
- `pqc/entropy`: random bytes from the system random source.
- `pqc/sha3`: SHA-3-256 and SHA-3-512 (FIPS 202).
- `pqc/shake`: SHAKE128 and SHAKE256 (FIPS 202).

## SHA-3 and SHAKE

```kj
import { sha3_256, sha3_512 } from 'pqc/sha3'
import { shake128, shake256 } from 'pqc/shake'
import { encodeHex } from 'pqc/encoding'

immut digest = sha3_256([byte(0x61), byte(0x62), byte(0x63)])
print(encodeHex(digest))

immut out = shake256([], 32)
print(out.length())
```

`sha3_256(bytes)` and `sha3_512(bytes)` return digest bytes. `shake128(bytes, length)` and
`shake256(bytes, length)` return `length` bytes.

## Random bytes

```kj
import { randomBytes } from 'pqc/entropy'

match (randomBytes(32)) {
    Ok(bytes) => print(bytes.length())
    Err(error) => print(error)
}
```

`randomBytes` reads from the operating system random source. The initial supported systems are
Linux and Windows through the existing host interface, and macOS through the same host interface.
It returns `Err` when the system source is unavailable.

## Byte helpers

`pqc/bytes.equal` compares two byte lists and reads every byte when lengths match. `pqc/bytes.wipe`
sets every byte of a mutable byte list to zero. Wiping clears that list value, but it cannot erase
other copies that may exist.

## Limits

- Only SHA-3-256, SHA-3-512, SHAKE128, SHAKE256, hex encoding, byte helpers and system entropy are
  implemented.
- ML-KEM, ML-DSA and SLH-DSA are not implemented yet.
- No security claim of production readiness or FIPS certification is made.
