Benchmark (Dec 2, 2026)
=======================

Benchmark code: https://github.com/nineteendo/jsonyx/blob/main/bench/__main__.py

For performance-critical applications, we recommend using:

- :pypi:`fastsimdjson`, :pypi:`orjson` or :pypi:`msgspec` for JSON encoding and
  decoding
- :pypi:`rapidjson` for writing JSON incrementally

Encoding JSON
-------------

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.230}*{2}{>{\raggedleft}\Y{.125}}>{\raggedleft}\Y{.145}*{3}{>{\raggedleft\arraybackslash}\Y{.125}}
    .. table::
        :class: longtable r2 r3 r4 r5 r6 r7

        ====================== ====== ====== ============ ======= ========== ============
        case                     json jsonyx fastsimdjson msgspec     orjson fastest time
        ====================== ====== ====== ============ ======= ========== ============
        7-bit character        10.10x  4.82x        1.20x   1.00x      1.20x      0.38 ns
        8-bit character         7.15x  4.65x        1.00x   3.54x      3.82x      0.58 ns
        11-bit character        3.55x  2.31x        1.00x   1.50x      1.60x      1.60 ns
        16-bit character        3.71x  2.49x        1.00x   2.03x      2.17x      1.60 ns
        21-bit character        2.15x  1.36x        1.00x   1.36x      1.46x      3.52 ns
        7-in-16-bit character   5.10x  2.89x        1.17x   1.00x      1.09x      1.11 ns
        7-in-32-bit character   9.27x  4.93x        1.00x   2.45x      2.53x      0.70 ns
        11-in-32-bit character  3.93x  2.21x        1.00x   1.63x      1.76x      1.65 ns
        16-in-32-bit character  3.71x  2.28x        1.00x   2.07x      2.18x      1.96 ns
        double quote escape     1.00x  1.03x        1.73x   1.57x      1.59x      3.18 ns
        backslash escape        1.00x  1.04x        1.90x   1.85x      1.73x      2.90 ns
        character escape        1.00x  1.04x        1.63x   1.58x      1.50x      3.38 ns
        7-bit escape            1.02x  1.14x        1.00x   1.76x      1.02x      5.19 ns
        null                    6.11x  6.75x        1.28x   2.29x      1.00x      3.84 ns
        boolean                 5.41x  5.90x        1.29x   2.21x      1.00x      4.73 ns
        empty string            5.47x  5.86x        1.52x   1.36x      1.00x      4.92 ns
        fixed-point float      13.60x  9.99x        1.44x   1.07x      1.00x      7.12 ns
        scientific float       10.67x  9.54x        1.15x   1.90x      1.00x     28.67 ns
        minimum float          22.76x 21.20x        1.16x   1.00x      1.43x     23.81 ns
        maximum float          65.34x 64.25x        1.00x   1.25x      1.02x     30.20 ns
        32-bit (+) integer     10.20x 10.64x        1.16x   1.15x      1.00x      4.55 ns
        32-bit (-) integer      9.89x 10.34x        1.12x   1.17x      1.00x      4.84 ns
        64-bit (+) integer      5.19x  5.30x        1.44x   1.00x      2.66x     13.23 ns
        64-bit (-) integer      5.18x  5.14x        1.41x   1.00x      2.67x     13.55 ns
        >64-bit (+) integer     1.00x  1.06x   [#a1]_ DNF   1.11x [#a1]_ DNF     94.34 ns
        >64-bit (-) integer     1.00x  1.00x   [#a1]_ DNF   1.10x [#a1]_ DNF     96.11 ns
        empty list              7.51x  8.33x        1.74x   1.17x      1.00x      4.18 ns
        non-empty list         11.98x  4.41x        1.22x   1.60x      1.00x     11.45 ns
        empty dictionary        6.65x  8.93x        1.68x   1.38x      1.00x      4.40 ns
        non-empty dictionary    8.50x  4.09x        1.25x   1.46x      1.00x     21.07 ns
        ====================== ====== ====== ============ ======= ========== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character         9.55x  4.58x        1.13x   1.00x      1.13x      0.40 ns
            8-bit character         7.64x  4.93x        1.00x   4.42x      4.67x      0.54 ns
            11-bit character        3.53x  2.52x        1.00x   1.66x      1.76x      1.46 ns
            16-bit character        3.89x  2.95x        1.00x   2.49x      2.62x      1.59 ns
            21-bit character        1.86x  1.03x        1.00x   1.04x      1.12x      4.16 ns
            7-in-16-bit character   5.24x  2.96x        1.22x   1.00x      1.07x      1.06 ns
            7-in-32-bit character   9.84x  4.92x        1.00x   2.44x      2.52x      0.70 ns
            11-in-32-bit character  4.46x  2.14x        1.00x   1.48x      1.63x      1.49 ns
            16-in-32-bit character  3.82x  2.06x        1.00x   1.86x      1.96x      1.95 ns
            double quote escape     1.08x  1.00x        1.64x   1.46x      1.54x      3.27 ns
            backslash escape        1.11x  1.00x        1.76x   1.64x      1.66x      3.05 ns
            character escape        1.02x  1.00x        1.51x   1.35x      1.41x      3.57 ns
            7-bit escape            1.19x  1.18x        1.00x   1.63x      1.05x      5.04 ns
            null                    5.92x  6.28x        1.35x   1.41x      1.00x      3.84 ns
            boolean                 5.34x  5.07x        1.25x   1.36x      1.00x      4.99 ns
            empty string           11.20x  5.73x        1.43x   1.55x      1.00x      4.91 ns
            fixed-point float      12.60x  9.46x        1.28x   1.00x      1.00x      7.48 ns
            scientific float       11.25x 10.40x        1.15x   1.86x      1.00x     28.61 ns
            minimum float          27.29x 26.10x        1.23x   1.00x      1.48x     22.58 ns
            maximum float          68.00x 66.58x        1.00x   1.22x      1.03x     29.86 ns
            32-bit (+) integer     10.58x 10.61x        1.41x   1.18x      1.00x      4.51 ns
            32-bit (-) integer     10.38x 10.03x        1.37x   1.18x      1.00x      4.78 ns
            64-bit (+) integer      5.20x  5.04x        1.53x   1.00x      2.63x     13.43 ns
            64-bit (-) integer      5.39x  5.08x        1.55x   1.00x      2.67x     13.47 ns
            >64-bit (+) integer     1.02x  1.00x   [#b1]_ DNF   1.20x [#b1]_ DNF     91.00 ns
            >64-bit (-) integer     1.02x  1.00x   [#b1]_ DNF   1.17x [#b1]_ DNF     93.63 ns
            empty list              7.16x  8.03x        1.56x   1.18x      1.00x      4.39 ns
            non-empty list         12.14x  4.12x        1.16x   1.17x      1.00x     11.88 ns
            empty dictionary        6.57x  8.51x        1.61x   1.16x      1.00x      4.41 ns
            non-empty dictionary   10.98x  4.32x        1.19x   1.36x      1.00x     19.49 ns
            ====================== ====== ====== ============ ======= ========== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character        10.65x  4.69x        1.20x   1.00x      1.20x      0.39 ns
            8-bit character         9.35x  5.52x        1.00x   3.72x      3.98x      0.54 ns
            11-bit character        3.67x  2.10x        1.00x   1.56x      1.76x      1.54 ns
            16-bit character        4.18x  2.66x        1.00x   2.47x      2.64x      1.59 ns
            21-bit character        2.22x  1.50x        1.00x   1.61x      1.51x      3.68 ns
            7-in-16-bit character   4.36x  2.46x        1.00x   1.05x      1.11x      1.29 ns
            7-in-32-bit character   9.86x  5.29x        1.00x   2.78x      2.87x      0.70 ns
            11-in-32-bit character  3.90x  1.98x        1.00x   1.54x      1.37x      1.79 ns
            16-in-32-bit character  4.15x  3.20x        1.00x   2.40x      2.53x      1.96 ns
            double quote escape     1.01x  1.00x        1.51x   1.31x      1.38x      3.67 ns
            backslash escape        1.17x  1.00x        1.69x   1.44x      1.53x      3.27 ns
            character escape        1.17x  1.00x        1.68x   1.44x      1.53x      3.28 ns
            7-bit escape            1.11x  1.11x        1.00x   1.56x      1.03x      5.16 ns
            null                    6.15x  6.65x        1.27x   1.36x      1.00x      3.83 ns
            boolean                 4.97x  5.22x        1.26x   1.41x      1.00x      4.96 ns
            empty string           11.05x  6.23x        1.46x   1.53x      1.00x      4.91 ns
            fixed-point float      12.42x  9.38x        1.36x   1.00x      1.00x      7.23 ns
            scientific float       10.47x  9.62x        1.18x   1.84x      1.00x     28.84 ns
            minimum float          23.44x 22.31x        1.19x   1.00x      1.44x     23.15 ns
            maximum float          71.71x 70.76x        1.00x   1.20x      1.02x     30.28 ns
            32-bit (+) integer     14.24x 16.22x        1.30x   1.12x      1.00x      4.74 ns
            32-bit (-) integer     12.93x 14.98x        1.22x   1.11x      1.00x      5.20 ns
            64-bit (+) integer      6.48x  7.18x        1.58x   1.00x      2.59x     13.60 ns
            64-bit (-) integer      6.49x  6.78x        1.55x   1.00x      2.58x     13.93 ns
            >64-bit (+) integer     1.25x  1.34x   [#c1]_ DNF   1.00x [#c1]_ DNF     89.69 ns
            >64-bit (-) integer     1.23x  1.33x   [#c1]_ DNF   1.00x [#c1]_ DNF     91.26 ns
            empty list              7.55x  8.86x        1.69x   1.15x      1.00x      4.36 ns
            non-empty list         11.86x  4.53x        1.17x   1.35x      1.00x     11.94 ns
            empty dictionary        7.01x  9.26x        1.61x   1.04x      1.00x      4.44 ns
            non-empty dictionary   10.29x  4.62x        1.26x   1.70x      1.00x     19.65 ns
            ====================== ====== ====== ============ ======= ========== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character         5.84x  4.62x        1.17x   1.00x      1.19x      0.39 ns
            8-bit character         5.63x  4.59x        1.00x   3.89x      4.17x      0.55 ns
            11-bit character        3.60x  2.39x        1.00x   1.89x      1.98x      1.61 ns
            16-bit character        3.55x  2.35x        1.00x   2.21x      2.31x      1.60 ns
            21-bit character        2.12x  1.42x        1.00x   1.36x      1.43x      3.54 ns
            7-in-16-bit character   3.62x  2.46x        1.00x   1.04x      1.11x      1.29 ns
            7-in-32-bit character   8.64x  5.31x        1.00x   2.80x      2.89x      0.69 ns
            11-in-32-bit character  4.20x  2.60x        1.00x   1.83x      1.96x      1.60 ns
            16-in-32-bit character  3.71x  2.41x        1.00x   2.04x      2.19x      1.95 ns
            double quote escape     1.00x  1.45x        2.22x   1.99x      2.08x      2.42 ns
            backslash escape        1.00x  1.12x        1.84x   1.64x      1.73x      2.91 ns
            character escape        1.00x  1.04x        1.71x   1.53x      1.61x      3.15 ns
            7-bit escape            1.00x  1.32x        1.17x   1.96x      1.23x      4.31 ns
            null                    4.57x  5.53x        1.00x   1.22x      1.08x      4.49 ns
            boolean                 4.33x  5.06x        1.01x   1.41x      1.00x      4.99 ns
            empty string           10.17x  6.23x        1.29x   1.66x      1.00x      4.92 ns
            fixed-point float      11.98x  9.91x        1.26x   1.00x      1.08x      7.34 ns
            scientific float       10.66x  9.86x        1.18x   1.88x      1.00x     28.53 ns
            minimum float          24.27x 23.12x        1.26x   1.00x      1.50x     22.17 ns
            maximum float          81.09x 79.75x        1.00x   1.43x      1.20x     25.72 ns
            32-bit (+) integer     14.56x 16.83x        1.20x   1.00x      1.01x      5.05 ns
            32-bit (-) integer     13.21x 15.26x        1.16x   1.02x      1.00x      5.66 ns
            64-bit (+) integer      5.79x  6.80x        1.17x   1.00x      2.31x     16.73 ns
            64-bit (-) integer      7.23x  7.94x        1.52x   1.00x      2.35x     15.13 ns
            >64-bit (+) integer     1.15x  1.27x   [#d1]_ DNF   1.00x [#d1]_ DNF    101.99 ns
            >64-bit (-) integer     1.22x  1.29x   [#d1]_ DNF   1.00x [#d1]_ DNF    102.83 ns
            empty list              5.84x  7.56x        1.48x   1.04x      1.00x      5.11 ns
            non-empty list         11.79x  5.09x        1.37x   1.42x      1.00x     10.83 ns
            empty dictionary        5.47x  7.74x        1.35x   1.00x      1.01x      5.10 ns
            non-empty dictionary    9.71x  4.54x        1.10x   1.34x      1.00x     19.63 ns
            ====================== ====== ====== ============ ======= ========== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character        11.31x  5.06x        1.14x   1.00x      1.13x      0.40 ns
            8-bit character         9.55x  5.75x        1.00x   3.98x      4.28x      0.54 ns
            11-bit character        3.75x  2.49x        1.00x   1.68x      1.77x      1.58 ns
            16-bit character        3.97x  2.90x        1.00x   2.44x      2.50x      1.68 ns
            21-bit character        1.98x  1.28x        1.00x   1.23x      1.31x      4.13 ns
            7-in-16-bit character   5.12x  2.89x        1.17x   1.00x      1.07x      1.09 ns
            7-in-32-bit character   9.78x  4.90x        1.00x   2.44x      2.52x      0.70 ns
            11-in-32-bit character  5.08x  3.05x        1.00x   2.21x      2.44x      1.44 ns
            16-in-32-bit character  3.72x  2.30x        1.00x   1.96x      2.10x      2.04 ns
            double quote escape     1.00x  1.10x        1.63x   1.40x      1.53x      3.37 ns
            backslash escape        1.10x  1.00x        1.67x   1.45x      1.55x      3.28 ns
            character escape        1.00x  1.35x        1.86x   1.61x      1.72x      2.95 ns
            7-bit escape            1.16x  1.18x        1.00x   1.56x      1.02x      5.22 ns
            null                   10.43x  4.42x        1.15x   1.87x      1.00x      4.90 ns
            boolean                11.81x  4.55x        1.14x   1.56x      1.00x      4.77 ns
            empty string           16.68x  5.20x        1.48x   1.71x      1.00x      4.93 ns
            fixed-point float      15.04x  8.09x        1.35x   1.00x      1.04x      7.48 ns
            scientific float       10.44x  8.93x        1.17x   1.83x      1.00x     28.54 ns
            minimum float          25.69x 23.80x        1.19x   1.00x      1.44x     23.04 ns
            maximum float          66.76x 65.25x        1.00x   1.24x      1.04x     29.81 ns
            32-bit (+) integer     20.30x 16.05x        2.46x   1.26x      1.00x      4.76 ns
            32-bit (-) integer     18.36x 13.68x        2.13x   1.57x      1.00x      5.59 ns
            64-bit (+) integer      8.07x  6.38x        1.32x   1.00x      2.38x     14.61 ns
            64-bit (-) integer      7.75x  6.40x        1.25x   1.00x      2.30x     15.44 ns
            >64-bit (+) integer     1.50x  1.30x   [#e1]_ DNF   1.00x [#e1]_ DNF     90.25 ns
            >64-bit (-) integer     1.53x  1.30x   [#e1]_ DNF   1.00x [#e1]_ DNF     93.00 ns
            empty list             10.83x  7.36x        1.47x   1.03x      1.00x      4.85 ns
            non-empty list         15.22x  4.26x        1.00x   1.30x      1.07x     11.32 ns
            empty dictionary       10.36x  7.03x        1.30x   1.01x      1.00x      5.10 ns
            non-empty dictionary   15.68x  3.77x        1.14x   1.25x      1.00x     20.53 ns
            ====================== ====== ====== ============ ======= ========== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character        10.91x  5.81x        1.17x   1.00x      1.18x      0.39 ns
            8-bit character         9.62x  5.87x        1.00x   4.18x      4.43x      0.55 ns
            11-bit character        3.43x  2.42x        1.00x   1.87x      1.93x      1.45 ns
            16-bit character        3.68x  2.73x        1.00x   2.62x      2.70x      1.57 ns
            21-bit character        2.06x  1.42x        1.00x   1.44x      1.53x      3.51 ns
            7-in-16-bit character   4.00x  2.66x        1.14x   1.00x      1.09x      1.11 ns
            7-in-32-bit character   8.00x  4.82x        1.00x   2.77x      2.82x      0.71 ns
            11-in-32-bit character  4.21x  2.72x        1.00x   2.10x      2.22x      1.51 ns
            16-in-32-bit character  3.29x  2.18x        1.00x   1.99x      2.09x      2.04 ns
            double quote escape     1.00x  1.01x        1.49x   1.31x      1.37x      3.71 ns
            backslash escape        1.40x  1.00x        1.67x   1.60x      1.60x      3.40 ns
            character escape        1.02x  1.00x        1.54x   1.44x      1.38x      4.18 ns
            7-bit escape            1.14x  1.31x        1.04x   1.69x      1.00x      5.59 ns
            null                   11.43x  6.67x        1.15x   1.45x      1.00x      4.11 ns
            boolean                 9.17x  5.86x        1.15x   1.55x      1.00x      4.73 ns
            empty string           15.58x  6.86x        1.52x   1.72x      1.00x      4.92 ns
            fixed-point float      14.03x  8.55x        1.33x   1.00x      1.03x      7.62 ns
            scientific float       10.05x  8.69x        1.19x   1.85x      1.00x     28.58 ns
            minimum float          22.97x 21.33x        1.17x   1.00x      1.42x     23.46 ns
            maximum float          70.11x 69.04x        1.00x   1.24x      1.03x     29.90 ns
            32-bit (+) integer     19.83x 16.41x        2.36x   1.28x      1.00x      4.76 ns
            32-bit (-) integer     16.00x 14.06x        2.16x   1.53x      1.00x      5.63 ns
            64-bit (+) integer      7.42x  6.63x        1.36x   1.00x      2.39x     14.59 ns
            64-bit (-) integer      7.61x  6.76x        1.30x   1.00x      2.38x     15.09 ns
            >64-bit (+) integer     1.53x  1.33x   [#f1]_ DNF   1.00x [#f1]_ DNF     89.75 ns
            >64-bit (-) integer     1.51x  1.33x   [#f1]_ DNF   1.00x [#f1]_ DNF     91.76 ns
            empty list             10.93x  8.60x        1.42x   1.01x      1.00x      4.87 ns
            non-empty list         14.39x  5.23x        1.00x   1.24x      1.12x     11.01 ns
            empty dictionary       10.23x  8.79x        1.35x   1.00x      1.01x      5.02 ns
            non-empty dictionary   14.79x  4.64x        1.13x   1.21x      1.00x     20.48 ns
            ====================== ====== ====== ============ ======= ========== ============

Writing JSON Incrementally
--------------------------

.. versionadded:: 2.7

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.2300}*{4}{>{\raggedleft\arraybackslash}\Y{.1925}}
    .. table::
        :class: longtable r2 r3 r4 r5

        ====================== ====== ====== ========= ============
        case                     json jsonyx rapidjson fastest time
        ====================== ====== ====== ========= ============
        7-bit character         2.17x  1.00x     1.47x      1.86 ns
        8-bit character         1.93x  1.00x     4.00x      1.85 ns
        11-bit character        1.87x  1.00x     3.16x      2.66 ns
        16-bit character        1.87x  1.00x     4.12x      2.67 ns
        21-bit character        2.30x  1.00x     6.25x      2.72 ns
        7-in-16-bit character   2.04x  1.00x     1.53x      2.67 ns
        7-in-32-bit character   2.27x  1.00x     1.70x      2.97 ns
        11-in-32-bit character  2.29x  1.00x     3.50x      2.73 ns
        16-in-32-bit character  2.31x  1.00x     4.70x      2.72 ns
        double quote escape     1.08x  1.00x     2.37x      3.28 ns
        backslash escape        1.07x  1.00x     2.57x      3.05 ns
        character escape        1.07x  1.00x     2.21x      3.51 ns
        7-bit escape            1.07x  1.00x     3.32x      6.01 ns
        null                    9.65x  4.11x     1.00x     21.75 ns
        boolean                10.28x  4.18x     1.00x     22.32 ns
        empty string            9.16x  3.91x     1.00x     24.90 ns
        fixed-point float       5.27x  1.46x     1.00x     94.37 ns
        scientific float        2.37x  1.16x     1.00x    302.51 ns
        minimum float           1.76x  1.10x     1.00x    543.28 ns
        maximum float           1.19x  1.03x     1.00x   1992.69 ns
        32-bit (+) integer      4.81x  1.61x     1.00x     73.16 ns
        32-bit (-) integer      4.52x  1.51x     1.00x     77.97 ns
        64-bit (+) integer      3.00x  1.15x     1.00x    125.25 ns
        64-bit (-) integer      2.96x  1.14x     1.00x    126.53 ns
        >64-bit (+) integer     2.53x  1.00x     1.10x    165.42 ns
        >64-bit (-) integer     2.56x  1.00x     1.08x    167.98 ns
        empty list             23.72x  3.90x     1.00x     24.59 ns
        non-empty list         26.90x  3.97x     1.00x     42.38 ns
        empty dictionary       21.96x  3.16x     1.00x     31.68 ns
        non-empty dictionary   22.01x  3.80x     1.00x     72.48 ns
        ====================== ====== ====== ========= ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5

            ====================== ====== ====== ========= ============
            case                     json jsonyx rapidjson fastest time
            ====================== ====== ====== ========= ============
            7-bit character         2.16x  1.00x     1.48x      1.86 ns
            8-bit character         1.92x  1.00x     4.09x      1.85 ns
            11-bit character        1.70x  1.00x     3.27x      2.66 ns
            16-bit character        1.69x  1.00x     4.84x      2.66 ns
            21-bit character        2.52x  1.00x     6.47x      2.72 ns
            7-in-16-bit character   1.95x  1.00x     1.58x      2.67 ns
            7-in-32-bit character   2.39x  1.00x     1.70x      2.97 ns
            11-in-32-bit character  2.50x  1.00x     3.47x      2.72 ns
            16-in-32-bit character  2.52x  1.00x     4.95x      2.72 ns
            double quote escape     1.19x  1.00x     2.54x      3.29 ns
            backslash escape        1.23x  1.00x     3.00x      3.04 ns
            character escape        1.13x  1.00x     2.60x      3.52 ns
            7-bit escape            1.18x  1.00x     3.78x      6.02 ns
            null                    9.93x  4.69x     1.00x     19.81 ns
            boolean                 8.56x  3.70x     1.00x     24.60 ns
            empty string            8.95x  4.13x     1.00x     22.92 ns
            fixed-point float       5.19x  1.43x     1.00x     94.27 ns
            scientific float        2.31x  1.15x     1.00x    322.96 ns
            minimum float           1.66x  1.07x     1.00x    618.77 ns
            maximum float           1.17x  1.00x     1.00x   2071.10 ns
            32-bit (+) integer      4.18x  1.57x     1.00x     81.39 ns
            32-bit (-) integer      4.03x  1.55x     1.00x     84.61 ns
            64-bit (+) integer      2.89x  1.19x     1.00x    127.34 ns
            64-bit (-) integer      2.70x  1.14x     1.00x    136.58 ns
            >64-bit (+) integer     2.24x  1.00x     1.00x    174.57 ns
            >64-bit (-) integer     2.28x  1.00x     1.02x    175.55 ns
            empty list             24.44x  4.04x     1.00x     24.22 ns
            non-empty list         26.44x  3.77x     1.00x     43.14 ns
            empty dictionary       20.36x  2.98x     1.00x     32.86 ns
            non-empty dictionary   20.37x  3.75x     1.00x     72.22 ns
            ====================== ====== ====== ========= ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5

            ====================== ====== ====== ========= ============
            case                     json jsonyx rapidjson fastest time
            ====================== ====== ====== ========= ============
            7-bit character         2.35x  1.00x     1.38x      1.82 ns
            8-bit character         2.61x  1.00x     4.63x      1.58 ns
            11-bit character        2.27x  1.00x     3.78x      2.19 ns
            16-bit character        2.27x  1.00x     6.70x      2.19 ns
            21-bit character        2.17x  1.00x     6.74x      2.98 ns
            7-in-16-bit character   2.03x  1.00x     1.76x      2.58 ns
            7-in-32-bit character   3.29x  1.00x     1.64x      3.28 ns
            11-in-32-bit character  2.48x  1.00x     3.49x      2.98 ns
            16-in-32-bit character  2.20x  1.00x     5.47x      3.10 ns
            double quote escape     1.15x  1.00x     2.18x      3.53 ns
            backslash escape        1.28x  1.00x     2.34x      3.29 ns
            character escape        1.29x  1.00x     2.35x      3.28 ns
            7-bit escape            1.20x  1.00x     3.68x      5.74 ns
            null                    7.18x  3.80x     1.00x     21.69 ns
            boolean                 7.10x  3.44x     1.00x     23.71 ns
            empty string            6.08x  3.69x     1.00x     26.19 ns
            fixed-point float       4.57x  1.33x     1.00x     93.99 ns
            scientific float        2.15x  1.11x     1.00x    310.67 ns
            minimum float           1.63x  1.05x     1.00x    555.81 ns
            maximum float           1.16x  1.00x     1.00x   2185.60 ns
            32-bit (+) integer      3.88x  1.54x     1.00x     69.99 ns
            32-bit (-) integer      3.91x  1.51x     1.00x     71.14 ns
            64-bit (+) integer      2.23x  1.02x     1.00x    130.63 ns
            64-bit (-) integer      4.58x  1.35x     1.00x    124.47 ns
            >64-bit (+) integer     2.13x  1.00x     1.05x    162.73 ns
            >64-bit (-) integer     1.96x  1.00x     1.00x    171.24 ns
            empty list             19.31x  4.23x     1.00x     25.60 ns
            non-empty list         18.75x  3.55x     1.00x     46.32 ns
            empty dictionary       16.39x  3.11x     1.00x     32.48 ns
            non-empty dictionary   15.97x  3.57x     1.00x     76.08 ns
            ====================== ====== ====== ========= ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5

            ====================== ====== ====== ========= ============
            case                     json jsonyx rapidjson fastest time
            ====================== ====== ====== ========= ============
            7-bit character         1.36x  1.00x     1.32x      1.81 ns
            8-bit character         1.49x  1.00x     4.71x      1.57 ns
            11-bit character        2.04x  1.00x     4.00x      2.20 ns
            16-bit character        2.05x  1.00x     6.71x      2.19 ns
            21-bit character        2.08x  1.00x     6.29x      2.98 ns
            7-in-16-bit character   1.76x  1.00x     1.68x      2.43 ns
            7-in-32-bit character   1.98x  1.00x     1.68x      3.02 ns
            11-in-32-bit character  1.98x  1.00x     3.01x      3.14 ns
            16-in-32-bit character  2.09x  1.00x     5.74x      2.98 ns
            double quote escape     1.00x  1.25x     2.94x      2.81 ns
            backslash escape        1.00x  1.00x     2.54x      3.27 ns
            character escape        1.07x  1.00x     2.52x      3.29 ns
            7-bit escape            1.00x  1.06x     3.72x      5.42 ns
            null                    7.15x  3.70x     1.00x     21.72 ns
            boolean                 6.38x  3.05x     1.00x     27.13 ns
            empty string            6.83x  4.04x     1.00x     24.65 ns
            fixed-point float       4.43x  1.32x     1.00x     96.92 ns
            scientific float        2.11x  1.10x     1.00x    312.52 ns
            minimum float           1.61x  1.05x     1.00x    552.03 ns
            maximum float           1.15x  1.00x     1.00x   2118.16 ns
            32-bit (+) integer      3.46x  1.40x     1.00x     82.67 ns
            32-bit (-) integer      3.37x  1.39x     1.00x     85.06 ns
            64-bit (+) integer      2.44x  1.15x     1.00x    124.18 ns
            64-bit (-) integer      2.34x  1.09x     1.00x    130.10 ns
            >64-bit (+) integer     2.11x  1.00x     1.05x    159.70 ns
            >64-bit (-) integer     2.06x  1.00x     1.05x    162.02 ns
            empty list             19.70x  4.03x     1.00x     24.95 ns
            non-empty list         18.38x  3.40x     1.00x     48.04 ns
            empty dictionary       18.81x  3.34x     1.00x     29.90 ns
            non-empty dictionary   17.78x  3.60x     1.00x     74.25 ns
            ====================== ====== ====== ========= ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5

            ====================== ====== ====== ========= ============
            case                     json jsonyx rapidjson fastest time
            ====================== ====== ====== ========= ============
            7-bit character         2.34x  1.00x     1.27x      1.88 ns
            8-bit character         2.10x  1.00x     4.17x      1.88 ns
            11-bit character        1.85x  1.00x     3.45x      2.31 ns
            16-bit character        1.85x  1.00x     4.99x      2.32 ns
            21-bit character        2.29x  1.00x     7.20x      2.26 ns
            7-in-16-bit character   2.05x  1.00x     1.46x      2.32 ns
            7-in-32-bit character   2.50x  1.00x     1.70x      2.28 ns
            11-in-32-bit character  2.29x  1.00x     3.98x      2.26 ns
            16-in-32-bit character  2.30x  1.00x     5.37x      2.25 ns
            double quote escape     1.04x  1.00x     2.63x      2.92 ns
            backslash escape        1.12x  1.00x     2.63x      2.94 ns
            character escape        1.00x  1.39x     2.96x      2.60 ns
            7-bit escape            1.00x  1.02x     3.89x      5.06 ns
            null                   11.72x  5.59x     1.00x     19.01 ns
            boolean                11.19x  4.70x     1.00x     21.90 ns
            empty string           10.58x  4.74x     1.00x     22.63 ns
            fixed-point float       5.91x  1.72x     1.00x     80.71 ns
            scientific float        2.44x  1.20x     1.00x    279.80 ns
            minimum float           1.70x  1.08x     1.00x    575.82 ns
            maximum float           1.20x  1.01x     1.00x   2013.54 ns
            32-bit (+) integer      5.36x  2.07x     1.00x     65.64 ns
            32-bit (-) integer      5.17x  2.01x     1.00x     68.23 ns
            64-bit (+) integer      3.53x  1.38x     1.00x    104.96 ns
            64-bit (-) integer      3.44x  1.36x     1.00x    107.36 ns
            >64-bit (+) integer     2.72x  1.18x     1.00x    145.84 ns
            >64-bit (-) integer     2.67x  1.16x     1.00x    149.23 ns
            empty list             24.34x  4.81x     1.00x     24.04 ns
            non-empty list         27.16x  4.44x     1.00x     39.88 ns
            empty dictionary       20.71x  3.69x     1.00x     31.52 ns
            non-empty dictionary   23.01x  4.28x     1.00x     70.48 ns
            ====================== ====== ====== ========= ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5

            ====================== ====== ====== ========= ============
            case                     json jsonyx rapidjson fastest time
            ====================== ====== ====== ========= ============
            7-bit character         1.94x  1.00x     1.14x      2.11 ns
            8-bit character         1.93x  1.00x     3.69x      2.16 ns
            11-bit character        1.82x  1.00x     4.39x      1.82 ns
            16-bit character        1.81x  1.00x     6.48x      1.83 ns
            21-bit character        2.11x  1.00x     8.11x      2.00 ns
            7-in-16-bit character   1.72x  1.00x     1.68x      2.07 ns
            7-in-32-bit character   2.14x  1.00x     2.06x      2.00 ns
            11-in-32-bit character  2.13x  1.00x     4.49x      2.00 ns
            16-in-32-bit character  2.11x  1.00x     6.20x      1.99 ns
            double quote escape     1.00x  1.01x     2.34x      3.38 ns
            backslash escape        1.47x  1.00x     2.77x      2.96 ns
            character escape        1.09x  1.00x     2.37x      3.59 ns
            7-bit escape            1.00x  1.15x     4.80x      4.93 ns
            null                   15.59x  5.77x     1.00x     18.30 ns
            boolean                13.51x  4.94x     1.00x     21.28 ns
            empty string           11.69x  5.14x     1.00x     23.28 ns
            fixed-point float       7.34x  1.72x     1.00x     81.88 ns
            scientific float        2.95x  1.22x     1.00x    269.82 ns
            minimum float           2.01x  1.12x     1.00x    518.52 ns
            maximum float           1.22x  1.01x     1.00x   2118.95 ns
            32-bit (+) integer      6.08x  2.02x     1.00x     66.23 ns
            32-bit (-) integer      5.77x  2.00x     1.00x     70.27 ns
            64-bit (+) integer      3.93x  1.43x     1.00x    106.43 ns
            64-bit (-) integer      3.83x  1.40x     1.00x    109.58 ns
            >64-bit (+) integer     2.98x  1.16x     1.00x    148.56 ns
            >64-bit (-) integer     2.94x  1.18x     1.00x    150.66 ns
            empty list             29.59x  4.80x     1.00x     24.29 ns
            non-empty list         32.10x  4.43x     1.00x     39.50 ns
            empty dictionary       25.47x  3.79x     1.00x     31.59 ns
            non-empty dictionary   27.28x  4.44x     1.00x     70.06 ns
            ====================== ====== ====== ========= ============

Decoding JSON
-------------

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.230}*{2}{>{\raggedleft}\Y{.125}}>{\raggedleft}\Y{.145}*{3}{>{\raggedleft\arraybackslash}\Y{.125}}
    .. table::
        :class: longtable r2 r3 r4 r5 r6 r7

        ====================== ====== ====== ============ ============== ============ ============
        case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
        ====================== ====== ====== ============ ============== ============ ============
        outer space            34.64x  9.43x        1.00x          5.34x        9.49x      0.10 ns
        inner space             7.78x 10.32x        1.00x          5.19x        6.78x      0.10 ns
        7-bit character         3.74x  2.78x        1.09x          1.00x        1.98x      0.50 ns
        8-bit character         1.93x  1.66x        1.00x          1.45x        1.53x      1.79 ns
        11-bit character        2.31x  1.79x        1.00x          1.47x        1.55x      1.81 ns
        16-bit character        1.98x  1.62x        1.00x          1.34x        1.38x      2.68 ns
        21-bit character        1.65x  1.32x        1.00x          1.11x        1.00x      4.37 ns
        7-in-16-bit character   3.95x  2.74x        1.00x          1.18x        1.84x      0.83 ns
        7-in-32-bit character   2.45x  1.53x        1.32x          1.44x        1.00x      1.56 ns
        11-in-32-bit character  3.04x  2.26x        1.00x          1.79x        1.66x      1.83 ns
        16-in-32-bit character  2.56x  2.04x        1.00x          1.53x        1.40x      2.75 ns
        utf-8-sig character     3.53x  2.62x        1.00x          1.38x        2.25x      0.53 ns
        utf-16le character      1.55x  1.00x        2.16x          2.75x        2.75x      1.74 ns
        utf-16be character      1.50x  1.00x        2.09x          2.56x        2.58x      1.91 ns
        utf-32le character      1.47x  1.00x        3.14x          3.29x        3.20x      3.05 ns
        utf-32be character      1.39x  1.00x        2.71x          2.93x        2.72x      3.62 ns
        double quote escape     2.30x  1.97x        1.74x          2.02x        1.00x      3.16 ns
        backslash escape        2.30x  1.96x        1.74x          2.03x        1.00x      3.16 ns
        character escape        2.20x  1.79x        1.61x          1.88x        1.00x      3.43 ns
        7-bit escape            3.96x  3.77x        1.00x          3.37x        1.95x      3.59 ns
        8-bit escape            2.91x  2.77x        1.00x          2.93x        1.72x      4.87 ns
        11-bit escape           3.06x  2.86x        1.00x          3.01x        1.79x      4.79 ns
        16-bit escape           2.57x  2.39x        1.00x          2.85x        1.43x      5.71 ns
        21-bit escape           2.55x  2.44x        1.00x          2.59x        1.52x      9.96 ns
        null                    2.83x  3.45x        1.00x          2.09x        1.93x      7.46 ns
        boolean                 2.86x  3.45x        1.00x          1.55x        1.98x      7.79 ns
        empty string            2.20x  2.57x        1.00x          1.27x        1.10x     13.93 ns
        fixed-point float       2.73x  2.12x        1.15x          1.18x        1.00x     38.08 ns
        scientific float        2.81x  2.31x        1.07x          1.17x        1.00x     39.98 ns
        minimum float           8.79x  8.32x        1.00x          1.09x        1.08x     46.68 ns
        <minimum float         12.98x 12.60x        1.00x          1.12x        1.08x     45.82 ns
        maximum float           8.37x  7.74x        1.00x [#a2]_ 189.61x        1.32x     53.34 ns
        >maximum float          1.03x  1.00x [#a3]_ 1.04x     [#a4]_ DNF   [#a4]_ DNF    640.80 ns
        32-bit (+) integer      5.97x  3.27x        1.43x          1.63x        1.00x     10.83 ns
        32-bit (-) integer      4.40x  2.38x        1.00x          1.15x        1.06x     15.54 ns
        64-bit (+) integer      2.48x  1.52x        1.00x          1.11x        1.08x     48.13 ns
        64-bit (-) integer      2.51x  1.52x        1.00x          1.12x        1.10x     48.64 ns
        >64-bit (+) integer     1.43x  1.13x        1.00x          1.23x [#a5]_ 0.63x    111.51 ns
        >64-bit (-) integer     1.48x  1.14x        1.00x          1.23x [#a5]_ 0.66x    109.09 ns
        empty list              1.22x  1.52x        1.02x          1.27x        1.00x     64.30 ns
        empty dictionary        1.23x  1.31x        1.02x          1.15x        1.00x     63.28 ns
        ====================== ====== ====== ============ ============== ============ ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            35.34x 10.45x        1.00x          5.88x        9.00x      0.10 ns
            inner space            12.94x 10.44x        1.00x          5.34x        6.82x      0.10 ns
            7-bit character         3.77x  1.85x        1.07x          1.00x        2.00x      0.50 ns
            8-bit character         1.92x  1.39x        1.00x          1.44x        1.52x      1.80 ns
            11-bit character        2.68x  2.03x        1.00x          1.72x        1.54x      1.83 ns
            16-bit character        2.55x  2.09x        1.00x          1.88x        1.49x      2.56 ns
            21-bit character        1.86x  1.54x        1.00x          1.22x        1.01x      4.38 ns
            7-in-16-bit character   4.39x  2.77x        1.00x          1.18x        1.99x      0.83 ns
            7-in-32-bit character   3.37x  2.28x        1.00x          1.00x        1.35x      1.37 ns
            11-in-32-bit character  3.51x  3.26x        1.00x          2.02x        1.62x      1.87 ns
            16-in-32-bit character  3.19x  2.67x        1.00x          1.94x        1.49x      2.64 ns
            utf-8-sig character     3.49x  1.72x        1.00x          1.40x        2.25x      0.54 ns
            utf-16le character      1.70x  1.00x        2.18x          3.02x        2.77x      1.73 ns
            utf-16be character      1.66x  1.00x        2.15x          2.90x        2.66x      1.84 ns
            utf-32le character      1.32x  1.00x        2.20x          2.47x        2.19x      4.46 ns
            utf-32be character      1.36x  1.00x        2.33x          2.64x        2.33x      3.99 ns
            double quote escape     2.89x  1.84x        1.92x          2.10x        1.00x      2.92 ns
            backslash escape        2.88x  1.82x        1.88x          2.09x        1.00x      2.92 ns
            character escape        2.72x  1.88x        1.88x          2.13x        1.00x      2.93 ns
            7-bit escape            4.54x  3.61x        1.00x          3.34x        1.96x      3.60 ns
            8-bit escape            3.32x  2.67x        1.00x          2.90x        1.70x      4.90 ns
            11-bit escape           3.40x  2.73x        1.00x          3.08x        1.70x      4.96 ns
            16-bit escape           2.97x  2.43x        1.00x          3.11x        1.46x      5.65 ns
            21-bit escape           2.92x  2.45x        1.00x          2.55x        1.49x      9.94 ns
            null                    2.79x  3.44x        1.00x          1.63x        1.89x      7.52 ns
            boolean                 2.63x  3.61x        1.00x          1.73x        1.92x      8.00 ns
            empty string            2.94x  2.77x        1.00x          1.36x        1.12x     13.60 ns
            fixed-point float       2.68x  2.09x        1.17x          1.19x        1.00x     38.09 ns
            scientific float        2.62x  2.18x        1.04x          1.11x        1.00x     42.09 ns
            minimum float          10.10x  9.64x        1.00x          1.14x        1.11x     46.51 ns
            <minimum float         14.79x 14.38x        1.00x          1.13x        1.08x     46.81 ns
            maximum float           9.00x  8.74x        1.00x [#b2]_ 174.93x        1.33x     54.57 ns
            >maximum float          1.04x  1.00x [#b3]_ 1.01x     [#b4]_ DNF   [#b4]_ DNF    754.17 ns
            32-bit (+) integer      5.60x  3.20x        1.37x          1.71x        1.00x     11.38 ns
            32-bit (-) integer      4.35x  2.49x        1.00x          1.33x        1.04x     15.44 ns
            64-bit (+) integer      2.41x  1.59x        1.00x          1.13x        1.11x     46.51 ns
            64-bit (-) integer      2.44x  1.59x        1.00x          1.16x        1.12x     46.18 ns
            >64-bit (+) integer     1.31x  1.13x        1.00x          1.29x [#b5]_ 0.62x    114.46 ns
            >64-bit (-) integer     1.35x  1.17x        1.00x          1.28x [#b5]_ 0.65x    112.53 ns
            empty list              1.22x  1.32x        1.00x          1.14x        1.03x     61.88 ns
            empty dictionary        1.23x  1.32x        1.03x          1.14x        1.00x     63.02 ns
            ====================== ====== ====== ============ ============== ============ ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            31.87x  9.30x        1.00x          5.32x        7.90x      0.11 ns
            inner space             7.67x 10.18x        1.00x          7.70x        6.71x      0.10 ns
            7-bit character         3.74x  1.82x        1.06x          1.00x        1.98x      0.50 ns
            8-bit character         2.05x  1.52x        1.00x          1.46x        1.55x      1.81 ns
            11-bit character        2.19x  1.92x        1.00x          1.50x        1.59x      1.81 ns
            16-bit character        1.94x  1.75x        1.00x          1.58x        1.44x      2.61 ns
            21-bit character        1.65x  1.53x        1.00x          1.41x        1.01x      4.38 ns
            7-in-16-bit character   3.33x  2.74x        1.00x          1.23x        1.71x      0.82 ns
            7-in-32-bit character   2.04x  1.73x        1.23x          1.37x        1.00x      1.65 ns
            11-in-32-bit character  2.91x  2.61x        1.00x          2.36x        1.62x      1.84 ns
            16-in-32-bit character  2.53x  2.34x        1.00x          2.13x        1.43x      2.71 ns
            utf-8-sig character     3.45x  1.68x        1.00x          1.36x        2.21x      0.54 ns
            utf-16le character      1.28x  1.00x        2.16x          2.77x        2.78x      1.74 ns
            utf-16be character      1.25x  1.00x        2.04x          2.58x        2.58x      1.95 ns
            utf-32le character      1.01x  1.00x        2.45x          3.48x        2.37x      4.25 ns
            utf-32be character      1.15x  1.00x        2.27x          2.71x        2.26x      4.33 ns
            double quote escape     2.56x  2.20x        1.89x          2.11x        1.00x      2.91 ns
            backslash escape        2.56x  2.17x        1.90x          2.11x        1.00x      2.91 ns
            character escape        2.06x  2.09x        1.74x          1.94x        1.00x      3.17 ns
            7-bit escape            3.67x  3.68x        1.00x          3.10x        1.68x      3.84 ns
            8-bit escape            2.63x  2.63x        1.00x          2.76x        1.44x      5.37 ns
            11-bit escape           2.83x  2.88x        1.00x          2.99x        1.54x      5.06 ns
            16-bit escape           2.24x  2.27x        1.00x          2.53x        1.35x      6.40 ns
            21-bit escape           2.54x  2.48x        1.00x          2.36x        1.57x     10.18 ns
            null                    2.66x  3.01x        1.00x          1.48x        1.76x      8.47 ns
            boolean                 2.51x  3.11x        1.00x          1.35x        1.76x      8.70 ns
            empty string            2.37x  2.60x        1.00x          1.33x        1.09x     13.93 ns
            fixed-point float       2.52x  2.07x        1.12x          1.14x        1.00x     37.96 ns
            scientific float        2.49x  2.17x        1.03x          1.07x        1.00x     42.13 ns
            minimum float           8.87x  8.50x        1.00x          1.06x        1.11x     46.34 ns
            <minimum float         13.08x 12.59x        1.00x          1.08x        1.08x     45.54 ns
            maximum float           8.34x  7.88x        1.00x [#c2]_ 181.18x        1.38x     52.53 ns
            >maximum float          1.04x  1.00x [#c3]_ 1.04x     [#c4]_ DNF   [#c4]_ DNF    638.06 ns
            32-bit (+) integer      5.89x  3.10x        1.42x          1.48x        1.00x     11.28 ns
            32-bit (-) integer      4.45x  2.34x        1.00x          1.19x        1.01x     15.98 ns
            64-bit (+) integer      2.29x  1.52x        1.00x          1.10x        1.09x     46.72 ns
            64-bit (-) integer      2.33x  1.57x        1.00x          1.15x        1.11x     46.93 ns
            >64-bit (+) integer     1.33x  1.06x        1.00x          1.18x [#c5]_ 0.62x    115.26 ns
            >64-bit (-) integer     1.33x  1.09x        1.00x          1.19x [#c5]_ 0.63x    112.99 ns
            empty list              1.24x  1.34x        1.01x          1.12x        1.00x     59.99 ns
            empty dictionary        1.26x  1.41x        1.05x          1.14x        1.00x     60.23 ns
            ====================== ====== ====== ============ ============== ============ ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            26.88x  8.70x        1.00x          5.27x        7.91x      0.11 ns
            inner space            11.97x  9.59x        1.00x          7.66x        6.78x      0.10 ns
            7-bit character         3.63x  1.71x        1.07x          1.00x        2.03x      0.50 ns
            8-bit character         2.18x  1.66x        1.00x          1.60x        1.52x      1.81 ns
            11-bit character        2.34x  1.68x        1.00x          1.26x        1.55x      1.84 ns
            16-bit character        2.36x  1.91x        1.00x          1.74x        1.43x      2.64 ns
            21-bit character        1.76x  1.44x        1.00x          1.30x        1.01x      4.36 ns
            7-in-16-bit character   4.19x  2.73x        1.00x          1.26x        1.72x      0.83 ns
            7-in-32-bit character   2.53x  1.70x        1.22x          1.36x        1.00x      1.68 ns
            11-in-32-bit character  3.19x  2.41x        1.00x          2.13x        1.62x      1.85 ns
            16-in-32-bit character  2.98x  2.47x        1.00x          2.04x        1.42x      2.76 ns
            utf-8-sig character     3.51x  1.73x        1.00x          1.40x        2.26x      0.54 ns
            utf-16le character      1.67x  1.00x        2.50x          2.88x        3.07x      1.78 ns
            utf-16be character      1.57x  1.00x        2.26x          2.56x        2.74x      2.12 ns
            utf-32le character      1.37x  1.00x        2.59x          2.94x        2.53x      3.80 ns
            utf-32be character      1.34x  1.00x        2.36x          2.75x        2.36x      4.25 ns
            double quote escape     2.12x  2.06x        1.89x          2.11x        1.00x      2.92 ns
            backslash escape        2.11x  2.04x        1.88x          2.10x        1.00x      2.93 ns
            character escape        2.21x  1.98x        1.75x          2.07x        1.00x      3.15 ns
            7-bit escape            2.84x  3.48x        1.00x          3.15x        1.68x      3.83 ns
            8-bit escape            2.11x  2.58x        1.00x          2.91x        1.48x      5.15 ns
            11-bit escape           2.19x  2.73x        1.00x          2.83x        1.54x      5.06 ns
            16-bit escape           1.71x  2.17x        1.00x          2.76x        1.35x      6.44 ns
            21-bit escape           2.18x  2.40x        1.00x          2.30x        1.56x     10.18 ns
            null                    2.36x  3.07x        1.00x          1.36x        1.81x      8.21 ns
            boolean                 2.28x  3.22x        1.00x          1.58x        1.79x      8.43 ns
            empty string            2.21x  2.63x        1.00x          1.32x        1.13x     13.63 ns
            fixed-point float       2.55x  2.03x        1.14x          1.15x        1.00x     37.76 ns
            scientific float        2.71x  2.18x        1.05x          1.09x        1.00x     40.58 ns
            minimum float           8.91x  8.48x        1.00x          1.08x        1.09x     45.99 ns
            <minimum float         13.11x 12.77x        1.00x          1.10x        1.08x     45.45 ns
            maximum float           8.46x  8.06x        1.00x [#d2]_ 182.29x        1.38x     52.17 ns
            >maximum float          1.03x  1.00x [#d3]_ 1.04x     [#d4]_ DNF   [#d4]_ DNF    648.61 ns
            32-bit (+) integer      6.28x  3.37x        1.47x          1.65x        1.00x     10.76 ns
            32-bit (-) integer      4.47x  2.42x        1.00x          1.10x        1.00x     15.74 ns
            64-bit (+) integer      2.34x  1.55x        1.00x          1.10x        1.09x     46.57 ns
            64-bit (-) integer      2.40x  1.58x        1.00x          1.10x        1.10x     47.04 ns
            >64-bit (+) integer     1.38x  1.06x        1.00x          1.20x [#d5]_ 0.64x    112.19 ns
            >64-bit (-) integer     1.42x  1.09x        1.00x          1.21x [#d5]_ 0.65x    109.26 ns
            empty list              1.24x  1.33x        1.02x          1.11x        1.00x     60.40 ns
            empty dictionary        1.27x  1.37x        1.03x          1.19x        1.00x     59.44 ns
            ====================== ====== ====== ============ ============== ============ ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            37.25x  9.68x        1.00x          5.86x        8.76x      0.10 ns
            inner space             7.23x  9.80x        1.00x          7.85x        6.91x      0.09 ns
            7-bit character         3.66x  1.73x        1.07x          1.00x        2.00x      0.49 ns
            8-bit character         1.93x  1.39x        1.00x          1.34x        1.54x      1.79 ns
            11-bit character        2.51x  1.94x        1.00x          1.48x        1.68x      1.67 ns
            16-bit character        2.21x  1.82x        1.00x          1.63x        1.61x      2.39 ns
            21-bit character        1.81x  1.52x        1.00x          1.39x        1.08x      4.10 ns
            7-in-16-bit character   4.20x  2.93x        1.00x          1.38x        1.88x      0.75 ns
            7-in-32-bit character   2.36x  1.65x        1.17x          1.35x        1.00x      1.69 ns
            11-in-32-bit character  3.46x  2.72x        1.00x          2.42x        1.76x      1.69 ns
            16-in-32-bit character  2.89x  2.41x        1.00x          1.96x        1.62x      2.51 ns
            utf-8-sig character     3.54x  1.74x        1.00x          1.41x        2.31x      0.53 ns
            utf-16le character      1.53x  1.00x        2.18x          2.69x        2.79x      1.83 ns
            utf-16be character      1.48x  1.00x        2.16x          2.53x        2.62x      2.04 ns
            utf-32le character      1.25x  1.00x        2.25x          2.57x        2.26x      4.83 ns
            utf-32be character      1.24x  1.00x        2.16x          2.53x        2.24x      4.94 ns
            double quote escape     2.07x  2.12x        1.86x          2.20x        1.00x      2.92 ns
            backslash escape        1.91x  1.97x        1.72x          2.04x        1.00x      3.15 ns
            character escape        1.86x  2.04x        1.71x          2.04x        1.00x      3.16 ns
            7-bit escape            4.27x  4.12x        1.00x          3.80x        1.91x      3.33 ns
            8-bit escape            3.46x  3.37x        1.00x          3.71x        1.82x      4.09 ns
            11-bit escape           3.30x  3.10x        1.00x          3.25x        1.59x      4.72 ns
            16-bit escape           3.15x  2.94x        1.00x          3.35x        1.75x      4.95 ns
            21-bit escape           2.94x  2.79x        1.00x          2.81x        1.62x      9.16 ns
            null                    2.61x  3.20x        1.00x          1.39x        1.96x      8.22 ns
            boolean                 2.62x  3.35x        1.00x          1.58x        1.91x      8.39 ns
            empty string            2.33x  2.60x        1.00x          1.32x        1.19x     13.54 ns
            fixed-point float       2.62x  2.09x        1.08x          1.13x        1.00x     35.77 ns
            scientific float        2.65x  2.24x        1.00x          1.10x        1.19x     37.61 ns
            minimum float          10.41x  9.91x        1.00x          1.09x        1.13x     41.65 ns
            <minimum float         16.13x 15.71x        1.00x          1.13x        1.14x     40.64 ns
            maximum float           9.37x  8.83x        1.00x [#e2]_ 192.63x        1.41x     49.40 ns
            >maximum float          1.04x  1.00x [#e3]_ 1.05x     [#e4]_ DNF   [#e4]_ DNF    703.45 ns
            32-bit (+) integer      5.57x  3.05x        1.47x          1.47x        1.00x     11.94 ns
            32-bit (-) integer      3.87x  2.15x        1.00x          1.09x        1.03x     17.59 ns
            64-bit (+) integer      2.45x  1.49x        1.00x          1.07x        1.10x     45.51 ns
            64-bit (-) integer      2.49x  1.59x        1.00x          1.14x        1.16x     44.87 ns
            >64-bit (+) integer     1.37x  1.09x        1.00x          1.19x [#e5]_ 0.56x    119.29 ns
            >64-bit (-) integer     1.31x  1.14x        1.00x          1.21x [#e5]_ 0.57x    116.09 ns
            empty list              1.31x  1.49x        1.00x          1.13x        1.01x     52.23 ns
            empty dictionary        1.25x  1.47x        1.03x          1.13x        1.00x     53.28 ns
            ====================== ====== ====== ============ ============== ============ ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            40.94x  7.87x        1.00x          5.36x        8.03x      0.10 ns
            inner space            14.49x  8.65x        1.00x          7.73x        6.85x      0.10 ns
            7-bit character         3.12x  1.69x        1.04x          1.00x        1.98x      0.50 ns
            8-bit character         1.79x  1.40x        1.00x          1.34x        1.53x      1.80 ns
            11-bit character        2.36x  1.93x        1.00x          1.49x        1.71x      1.68 ns
            16-bit character        2.27x  1.96x        1.00x          1.76x        1.67x      2.33 ns
            21-bit character        1.72x  1.54x        1.00x          1.40x        1.10x      4.07 ns
            7-in-16-bit character   3.86x  2.92x        1.00x          1.36x        1.88x      0.76 ns
            7-in-32-bit character   2.10x  1.68x        1.17x          1.35x        1.00x      1.68 ns
            11-in-32-bit character  3.23x  2.81x        1.00x          2.23x        1.76x      1.70 ns
            16-in-32-bit character  2.93x  2.60x        1.00x          2.12x        1.65x      2.43 ns
            utf-8-sig character     3.08x  1.74x        1.00x          1.41x        2.28x      0.53 ns
            utf-16le character      1.42x  1.00x        2.22x          2.78x        2.92x      1.74 ns
            utf-16be character      1.36x  1.00x        2.06x          2.54x        2.64x      2.01 ns
            utf-32le character      1.13x  1.00x        2.19x          2.59x        2.31x      4.76 ns
            utf-32be character      1.15x  1.00x        2.28x          2.60x        2.29x      4.74 ns
            double quote escape     2.69x  2.07x        1.84x          2.11x        1.00x      2.94 ns
            backslash escape        2.52x  1.94x        1.73x          1.97x        1.00x      3.15 ns
            character escape        2.51x  1.92x        1.72x          1.97x        1.00x      3.16 ns
            7-bit escape            4.43x  3.85x        1.00x          3.55x        1.92x      3.38 ns
            8-bit escape            3.66x  3.18x        1.00x          3.63x        1.83x      4.08 ns
            11-bit escape           3.30x  2.97x        1.00x          3.18x        1.62x      4.71 ns
            16-bit escape           3.13x  2.85x        1.00x          3.27x        1.77x      4.95 ns
            21-bit escape           2.86x  2.53x        1.00x          2.83x        1.63x      9.17 ns
            null                    2.26x  2.86x        1.00x          1.35x        1.90x      8.46 ns
            boolean                 2.28x  3.11x        1.00x          1.37x        1.80x      8.81 ns
            empty string            2.58x  3.09x        1.00x          1.32x        1.32x     12.18 ns
            fixed-point float       2.50x  2.08x        1.10x          1.19x        1.00x     34.27 ns
            scientific float        2.52x  2.12x        1.00x          1.14x        1.14x     38.00 ns
            minimum float           9.42x  8.97x        1.00x          1.21x        1.13x     40.50 ns
            <minimum float         14.49x 13.97x        1.00x          1.26x        1.16x     38.94 ns
            maximum float           8.52x  7.64x        1.00x [#f2]_ 213.44x        1.51x     47.74 ns
            >maximum float          1.07x  1.00x [#f3]_ 1.07x     [#f4]_ DNF   [#f4]_ DNF    593.17 ns
            32-bit (+) integer      5.51x  2.79x        1.35x          1.51x        1.00x     11.76 ns
            32-bit (-) integer      4.08x  2.15x        1.00x          1.24x        1.09x     15.87 ns
            64-bit (+) integer      2.51x  1.55x        1.00x          1.11x        1.16x     42.58 ns
            64-bit (-) integer      2.56x  1.56x        1.00x          1.14x        1.15x     42.76 ns
            >64-bit (+) integer     1.36x  1.15x        1.00x          1.21x [#f5]_ 0.56x    116.11 ns
            >64-bit (-) integer     1.39x  1.16x        1.00x          1.24x [#f5]_ 0.57x    113.03 ns
            empty list              1.12x  1.41x        1.03x          1.19x        1.00x     58.21 ns
            empty dictionary        1.37x  1.51x        1.01x          1.12x        1.00x     51.21 ns
            ====================== ====== ====== ============ ============== ============ ============

.. warning:: The Python version of :mod:`jsonyx` is up to 89.62x slower, so
    make sure you have a
    `C compiler <https://wiki.python.org/moin/WindowsCompilers>`_ installed on
    Windows.
.. seealso:: :pypi:`floatium` and :pypi:`frepr` for enabling faster
    :class:`float` encoding.

.. rubric:: Footnotes

.. tab:: Python 3.15.2

    .. [#a1] integer exceeds 64-bit range
    .. [#a2] see :issue:`msgspec/msgspec#1403`
    .. [#a3] overflow, reparsed with :mod:`json`
    .. [#a4] overflow
    .. [#a5] converted to a float

.. only:: not latex

    .. tab:: Python 3.14.8

        .. [#b1] integer exceeds 64-bit range
        .. [#b2] see :issue:`msgspec/msgspec#1403`
        .. [#b3] overflow, reparsed with :mod:`json`
        .. [#b4] overflow
        .. [#b5] converted to a float

    .. tab:: Python 3.13.16

        .. [#c1] integer exceeds 64-bit range
        .. [#c2] see :issue:`msgspec/msgspec#1403`
        .. [#c3] overflow, reparsed with :mod:`json`
        .. [#c4] overflow
        .. [#c5] converted to a float

    .. tab:: Python 3.12.15

        .. [#d1] integer exceeds 64-bit range
        .. [#d2] see :issue:`msgspec/msgspec#1403`
        .. [#d3] overflow, reparsed with :mod:`json`
        .. [#d4] overflow
        .. [#d5] converted to a float

    .. tab:: Python 3.11.17

        .. [#e1] integer exceeds 64-bit range
        .. [#e2] see :issue:`msgspec/msgspec#1403`
        .. [#e3] overflow, reparsed with :mod:`json`
        .. [#e4] overflow
        .. [#e5] converted to a float

    .. tab:: Python 3.10.22

        .. [#f1] integer exceeds 64-bit range
        .. [#f2] see :issue:`msgspec/msgspec#1403`
        .. [#f3] overflow, reparsed with :mod:`json`
        .. [#f4] overflow
        .. [#f5] converted to a float