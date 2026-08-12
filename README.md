# bomb-file

A classic decompression bomb (`42.zip`): **42 KB** on disk, **4.5 PB** when fully extracted.

> **WARNING:** extracting this file recursively will fill your disk and OOM your machine. Do NOT run `unzip bomb.zip` at depth. This repo exists for education and archive-scanner testing only.

## The file

| property        | value                                   |
|-----------------|-----------------------------------------|
| file            | `42.zip`                                |
| size on disk    | 42,838 bytes (~42 KB)                   |
| top-level files | 16 archives, 34,902 bytes each          |
| total size      | 4,503,599,626,321,920 bytes (~4.5 PB)   |
| password        | `42` (encrypted so you don't extract it by accident) |

## How it actually works

A zip bomb does not rely on one hyper-compressed file. It relies on **recursive nesting + multiplication**.

1. **DEFLATE's ratio limit.** The deflate algorithm (used by zip) can compress a stream by at most ~1032:1 (its LZ77 window is 32 KB, max match 258 bytes, ~2–3 byte tokens). So no single file can go from kilobytes to petabytes — you can only get ~1000× per compression step.

2. **Nested archives multiply it.** If each archive contains 16 copies of a smaller archive, and that chain is 5 levels deep, extraction at the bottom yields **16^5 = 1,048,576** archives, each containing a 4.3 GB file of zeros (the most compressible payload possible).

3. **The math chain** (16× per level, 5 levels):

```
16 ×  4,294,967,295 B =       68.7 GB
16 ×     68.7 GB       =        1.1 TB
16 ×      1.1 TB       =       17.6 TB
16 ×     17.6 TB       =      281.5 TB
16 ×    281.5 TB       =        4.5 PB
```

4. **Who gets hurt.** An antivirus or scanner that recursively extracts archives to scan their contents will keep decompressing and decompressing — consuming every byte of RAM and disk until the system dies. A single flat `unzip` pass is harmless (you only get 16 small files), which is why dumb detectors miss it and recursive detectors die.

5. **Why the file is so small.** The bottom layer is one 4.3 GB zero file compressed once (~4.4 MB). Each level above re-packs 16 copies of the previous level; the copies are stored with the *minimum* header overhead, and identical kernels are shared, so the total stays in the tens of kilobytes. This is the classic `42.zip` construction (named after its ~42 KB size and the tradition of password `42`).

## Rebuild it yourself

`make_bomb.py` regenerates the same construction from scratch — spec the payload, fan-out and depth, get a nested zip bomb:

```sh
python3 make_bomb.py --depth 5 --fanout 16 --payload-mib 4096 -o bomb.zip
```

It builds bottom-up: a highly-compressible zero payload is compressed into an archive, then that archive is replicated `fanout` times per level, `depth` levels deep. The resulting file's fully-extracted size = `payload × fanout^depth`.

## Variants

All variants do the same thing — start at a few KB and grow until the disk is full:

| file        | what it is                                                          |
|-------------|---------------------------------------------------------------------|
| `42.zip`    | passive: 42 KB that exp/rexpands to 4.5 PB when fully extracted     |
| `bomb.bat`  | Windows batch: writes `bomb_N.dat` files, doubling size each step   |
| `bomb.exe`  | Windows binary: same exponential growth, no runtime deps            |
| `bomb.c`    | source for `bomb.exe` (compiles with any C compiler)                |

### bomb.bat / bomb.exe behavior

1. Creates `bomb_0.dat` = 1 KB of zeros.
2. Each iteration doubles: `bomb_1.dat` = 2 KB, `bomb_2.dat` = 4 KB ...
3. Keeps going until the disk is full or the write fails.
4. Same exponential curve as the zip bomb (KB → GB → TB → PB), just filled greedily
   instead of waiting for a victim to unpack.

Compile `bomb.exe` from source if you prefer your own build:

```sh
# on Windows (mingw or any gcc)
gcc -O2 -Wall -o bomb.exe bomb.c
# or from Linux
make bomb.exe   # needs mingw-w64-gcc
```

## Safe inspection

Listing (never extracting) with Python or bsdtar:

```sh
python3 - <<'EOF'
import zipfile
z = zipfile.ZipFile('42.zip')
for i in z.infolist():
    print(i.filename, i.file_size)
EOF
```

The top level lists 16 small archives. The horror only begins if you recurse into them.

## Password

The authentic file is AES-encrypted with password `42` (a tradition for this bomb, to stop the careless from detonating it). Tools: `bsdtar -xf 42.zip` will prompt for it.