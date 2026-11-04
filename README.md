# Ready, Set, Boole!

A 42 project exploring Boolean algebra and set theory in C++17.

- **ex00–02:** bitwise addition, multiplication, and Gray code
- **ex03–07:** Boolean evaluation, truth tables, NNF, CNF, and SAT
- **ex08–09:** powersets and set evaluation
- **ex10–11:** coordinate mapping and its inverse (optional)

## Build and test

Requires a C++17 compiler and Make.

```sh
make          # build all exercises
make test     # run examples and tests
make fclean   # remove build files
```

Each exercise can also be built and tested separately:

```sh
make -C ex00
make -C ex00 test
./ex00/adder 4 2
```

## Resources

- [Boolean algebra notes](https://www3.risc.jku.at/education/courses/ss2016/alg-bio/2016-04-21.pdf)
- [Karnaugh maps](https://en.wikipedia.org/wiki/Karnaugh_map)
- [Video resource](https://www.youtube.com/watch?v=nkvVR-sKJT8)
