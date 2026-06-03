# Tarball

A lightweight tarball utility written in C — tar does not itself compress files.

## Quick Start

```bash
gcc -o nob nob.c   # compile (one time)
./nob               # run
```

## Usage

### Create a tar archive

```bash
tar --create -f data.tar ./data
```

### Extract a tar archive

```bash
tar -xvf test.tar
```

## References

- [Tar — Wikipedia](https://en.wikipedia.org/wiki/Tar_(computing))
- [gf2 — GitHub](https://github.com/nakst/gf)
