Benchmark (Dec 14, 2026)
========================

Benchmark code: https://github.com/nineteendo/jsonyx/blob/main/bench/__main__.py

Input sizes are automatically adjusted so that each benchmark runs for at
least 0.04 seconds (or reaches a size of 2^26). Reported times are the minimum
of 5 runs, normalized per unit of work and expressed as a multiplier of the
fastest result.

For performance-critical applications, we recommend:

- :pypi:`pyrjson` for JSON encoding
- :pypi:`fastsimdjson` for JSON decoding and incremental encoding

Encoding JSON
-------------

Measures the time to encode a fresh object as compact UTF-8 :class:`bytes`.

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.230}*{5}{>{\raggedleft\arraybackslash}\Y{.154}}
    .. table::
        :class: longtable r2 r3 r4 r5 r6

        ====================== ====== ====== ============ ===== ============
        case                     json jsonyx fastsimdjson rjson fastest time
        ====================== ====== ====== ============ ===== ============
        7-bit character        20.77x  5.91x        2.85x 1.00x      0.19 ns
        8-bit character         7.09x  3.15x        1.00x 2.41x      0.59 ns
        11-bit character        4.08x  2.22x        1.05x 1.00x      1.39 ns
        16-bit character        3.44x  1.87x        1.00x 1.41x      1.74 ns
        21-bit character        3.26x  1.87x        1.79x 1.00x      2.33 ns
        copy 7-bit character   20.89x 14.31x        2.88x 1.00x      0.19 ns
        copy 8-bit character    2.84x  2.56x        1.49x 1.00x      1.49 ns
        copy 11-bit character   4.09x  3.58x        2.17x 1.00x      1.39 ns
        copy 16-bit character   2.44x  2.14x        1.71x 1.00x      2.46 ns
        copy 21-bit character   3.18x  2.92x        3.14x 1.00x      2.43 ns
        7-in-16-bit character  12.65x  5.11x        2.95x 1.00x      0.45 ns
        7-in-32-bit character  13.59x  5.98x        1.54x 1.00x      0.48 ns
        11-in-32-bit character  4.61x  2.46x        1.09x 1.00x      1.43 ns
        16-in-32-bit character  3.54x  1.95x        1.00x 1.61x      2.07 ns
        double quote escape     1.84x  1.58x        1.21x 1.00x      1.79 ns
        backslash escape        1.65x  1.47x        1.20x 1.00x      1.79 ns
        character escape        1.91x  1.76x        1.20x 1.00x      1.79 ns
        7-bit escape            2.11x  2.28x        1.40x 1.00x      2.57 ns
        null                    5.29x  4.35x        1.08x 1.00x      4.84 ns
        boolean                 5.48x  4.42x        1.29x 1.00x      4.95 ns
        empty string            5.04x  4.15x        1.34x 1.00x      5.46 ns
        zero float             22.61x  6.23x        2.28x 1.00x      4.33 ns
        fixed-point float       5.55x  2.02x        1.10x 1.00x     20.88 ns
        scientific float       14.65x  1.95x        1.59x 1.00x     20.96 ns
        minimum float          22.62x  2.20x        1.18x 1.00x     24.10 ns
        maximum float          99.97x  2.64x        1.58x 1.00x     19.60 ns
        zero integer           10.70x  7.60x        2.20x 1.00x      2.92 ns
        32-bit (+) integer      7.08x  3.51x        1.45x 1.00x      8.97 ns
        32-bit (-) integer      6.92x  3.42x        1.47x 1.00x      9.09 ns
        64-bit (+) integer      5.32x  2.55x        1.42x 1.00x     16.73 ns
        64-bit (-) integer      5.33x  3.22x        1.45x 1.00x     16.71 ns
        >64-bit (+) integer     1.02x  1.00x   [#a1]_ DNF 2.68x     97.06 ns
        >64-bit (-) integer     1.00x  1.00x   [#a1]_ DNF 1.26x     93.36 ns
        empty list              4.71x  4.60x        1.02x 1.00x      6.84 ns
        non-empty list         11.58x  3.90x        1.14x 1.00x     12.23 ns
        empty dictionary        4.23x  4.63x        1.01x 1.00x      7.10 ns
        non-empty dictionary    8.04x  3.67x        1.09x 1.00x     21.43 ns
        ====================== ====== ====== ============ ===== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         19.24x  6.69x        2.46x 1.00x      0.20 ns
            8-bit character          7.26x  3.95x        1.00x 2.45x      0.57 ns
            11-bit character         3.35x  1.62x        1.00x 1.20x      1.56 ns
            16-bit character         3.70x  2.03x        1.00x 2.22x      1.69 ns
            21-bit character         3.24x  1.58x        1.49x 1.00x      2.41 ns
            copy 7-bit character    20.95x 16.02x        2.70x 1.00x      0.19 ns
            copy 8-bit character     3.14x  2.93x        1.65x 1.00x      1.32 ns
            copy 11-bit character    2.76x  2.20x        1.61x 1.00x      1.89 ns
            copy 16-bit character    1.77x  1.44x        1.17x 1.00x      3.52 ns
            copy 21-bit character    3.22x  2.72x        2.79x 1.00x      2.44 ns
            7-in-16-bit character   10.50x  3.89x        2.57x 1.00x      0.51 ns
            7-in-32-bit character   15.50x  6.20x        1.64x 1.00x      0.45 ns
            11-in-32-bit character   5.07x  2.02x        1.32x 1.00x      1.32 ns
            16-in-32-bit character   3.66x  1.75x        1.00x 1.62x      2.05 ns
            double quote escape      2.35x  1.97x        1.39x 1.00x      1.55 ns
            backslash escape         2.23x  1.89x        1.38x 1.00x      1.55 ns
            character escape         2.37x  1.77x        1.35x 1.00x      1.55 ns
            7-bit escape             3.54x  3.33x        1.00x 1.01x      1.87 ns
            null                     4.77x  3.84x        1.04x 1.00x      5.09 ns
            boolean                  5.31x  4.23x        1.28x 1.00x      5.17 ns
            empty string            10.70x  4.29x        1.41x 1.00x      5.27 ns
            zero float              21.40x  5.91x        2.68x 1.00x      4.72 ns
            fixed-point float        6.12x  2.06x        1.29x 1.00x     20.36 ns
            scientific float        17.51x  2.37x        1.60x 1.00x     20.96 ns
            minimum float           24.97x  2.16x        1.16x 1.00x     24.29 ns
            maximum float          109.67x  3.14x        1.69x 1.00x     18.32 ns
            zero integer             9.62x  6.63x        1.67x 1.00x      3.41 ns
            32-bit (+) integer       7.46x  3.67x        1.29x 1.00x      9.42 ns
            32-bit (-) integer       7.06x  3.71x        1.34x 1.00x      9.54 ns
            64-bit (+) integer       5.27x  2.61x        1.56x 1.00x     17.45 ns
            64-bit (-) integer       5.41x  2.69x        1.59x 1.00x     17.54 ns
            >64-bit (+) integer      1.01x  1.00x   [#b1]_ DNF 2.73x    100.65 ns
            >64-bit (-) integer      1.00x  1.08x   [#b1]_ DNF 1.31x     93.55 ns
            empty list               4.43x  4.19x        1.07x 1.00x      7.29 ns
            non-empty list          11.35x  3.68x        1.10x 1.00x     12.64 ns
            empty dictionary         4.51x  4.91x        1.12x 1.00x      6.65 ns
            non-empty dictionary    10.01x  3.59x        1.23x 1.00x     21.61 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         22.08x  6.31x        2.88x 1.00x      0.19 ns
            8-bit character          8.16x  3.97x        1.00x 3.21x      0.63 ns
            11-bit character         4.49x  2.32x        1.25x 1.00x      1.27 ns
            16-bit character         3.53x  2.09x        1.00x 1.16x      1.90 ns
            21-bit character         3.57x  2.10x        1.82x 1.00x      2.31 ns
            copy 7-bit character    20.43x 13.20x        2.63x 1.00x      0.20 ns
            copy 8-bit character     2.55x  2.22x        1.14x 1.00x      2.00 ns
            copy 11-bit character    4.45x  3.90x        2.33x 1.00x      1.28 ns
            copy 16-bit character    3.03x  2.76x        1.93x 1.00x      2.22 ns
            copy 21-bit character    3.40x  3.11x        3.10x 1.00x      2.44 ns
            7-in-16-bit character   14.31x  6.70x        3.32x 1.00x      0.40 ns
            7-in-32-bit character   15.21x  6.85x        1.62x 1.00x      0.46 ns
            11-in-32-bit character   5.22x  2.30x        1.31x 1.00x      1.21 ns
            16-in-32-bit character   3.99x  2.33x        1.00x 1.63x      2.06 ns
            double quote escape      1.82x  1.35x        1.00x 1.14x      2.10 ns
            backslash escape         1.84x  1.23x        1.00x 1.12x      2.13 ns
            character escape         1.86x  1.43x        1.00x 1.14x      2.10 ns
            7-bit escape             3.20x  2.91x        1.00x 1.46x      1.85 ns
            null                     5.29x  4.43x        1.11x 1.00x      4.38 ns
            boolean                  6.46x  5.12x        1.63x 1.00x      4.08 ns
            empty string            11.36x  4.73x        1.51x 1.00x      4.77 ns
            zero float              23.28x  7.04x        2.94x 1.00x      3.82 ns
            fixed-point float        5.55x  2.26x        1.26x 1.00x     18.72 ns
            scientific float        14.42x  2.15x        1.63x 1.00x     21.01 ns
            minimum float           21.70x  2.06x        1.11x 1.00x     24.87 ns
            maximum float          141.70x  3.20x        1.73x 1.00x     18.23 ns
            zero integer            16.80x  6.39x        1.77x 1.00x      3.64 ns
            32-bit (+) integer       8.76x  3.56x        1.30x 1.00x      9.48 ns
            32-bit (-) integer       7.57x  3.15x        1.27x 1.00x     11.08 ns
            64-bit (+) integer       6.12x  2.93x        1.28x 1.00x     20.43 ns
            64-bit (-) integer       7.00x  3.28x        1.48x 1.00x     17.70 ns
            >64-bit (+) integer      1.00x  1.10x   [#c1]_ DNF 2.23x    111.56 ns
            >64-bit (-) integer      1.14x  1.18x   [#c1]_ DNF 1.00x    101.87 ns
            empty list               4.76x  4.98x        1.11x 1.00x      7.08 ns
            non-empty list          10.52x  3.85x        1.16x 1.00x     13.15 ns
            empty dictionary         4.83x  5.49x        1.09x 1.00x      6.38 ns
            non-empty dictionary    12.51x  4.68x        1.44x 1.00x     16.37 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         11.70x  6.88x        3.18x 1.00x      0.21 ns
            8-bit character          5.81x  3.64x        1.00x 2.86x      0.62 ns
            11-bit character         3.51x  2.27x        1.00x 1.11x      1.86 ns
            16-bit character         3.08x  1.87x        1.00x 1.58x      1.87 ns
            21-bit character         2.85x  1.64x        1.35x 1.00x      2.67 ns
            copy 7-bit character    12.24x 14.18x        2.81x 1.00x      0.19 ns
            copy 8-bit character     2.04x  2.54x        1.66x 1.00x      1.53 ns
            copy 11-bit character    3.13x  2.99x        1.63x 1.00x      1.88 ns
            copy 16-bit character    1.75x  1.68x        1.33x 1.00x      3.29 ns
            copy 21-bit character    2.78x  2.84x        2.60x 1.00x      2.64 ns
            7-in-16-bit character    9.23x  4.90x        2.58x 1.00x      0.51 ns
            7-in-32-bit character   12.33x  6.29x        1.50x 1.00x      0.49 ns
            11-in-32-bit character   5.12x  2.62x        1.26x 1.00x      1.32 ns
            16-in-32-bit character   3.54x  1.95x        1.00x 1.60x      2.06 ns
            double quote escape      1.26x  1.40x        1.00x 1.15x      2.13 ns
            backslash escape         1.48x  1.27x        1.00x 1.13x      2.12 ns
            character escape         1.50x  1.41x        1.00x 1.12x      2.13 ns
            7-bit escape             2.21x  2.64x        1.00x 1.33x      2.04 ns
            null                     5.16x  4.83x        1.25x 1.00x      3.95 ns
            boolean                  4.40x  4.20x        1.19x 1.00x      4.93 ns
            empty string            10.09x  4.40x        1.34x 1.00x      4.97 ns
            zero float              25.17x  7.52x        2.93x 1.00x      3.58 ns
            fixed-point float        5.84x  2.26x        1.28x 1.00x     18.62 ns
            scientific float        14.75x  2.05x        1.72x 1.00x     20.81 ns
            minimum float           22.70x  2.16x        1.17x 1.00x     23.79 ns
            maximum float          113.21x  2.85x        1.70x 1.00x     18.31 ns
            zero integer            19.66x  6.50x        2.03x 1.00x      3.50 ns
            32-bit (+) integer       9.24x  3.40x        1.23x 1.00x     10.51 ns
            32-bit (-) integer       9.18x  3.08x        1.32x 1.00x     10.46 ns
            64-bit (+) integer       6.64x  2.67x        1.39x 1.00x     17.63 ns
            64-bit (-) integer       6.28x  2.43x        1.44x 1.00x     17.54 ns
            >64-bit (+) integer      1.00x  1.14x   [#d1]_ DNF 2.15x    119.17 ns
            >64-bit (-) integer      1.09x  1.23x   [#d1]_ DNF 1.00x    110.97 ns
            empty list               4.18x  4.72x        1.02x 1.00x      7.33 ns
            non-empty list          10.74x  4.24x        1.25x 1.00x     12.03 ns
            empty dictionary         4.50x  5.42x        1.14x 1.00x      6.13 ns
            non-empty dictionary    10.62x  4.25x        1.15x 1.00x     17.99 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         23.85x  5.83x        2.58x 1.00x      0.19 ns
            8-bit character          7.44x  2.97x        1.00x 2.39x      0.70 ns
            11-bit character         4.65x  2.21x        1.17x 1.00x      1.27 ns
            16-bit character         4.25x  2.19x        1.00x 1.24x      1.58 ns
            21-bit character         3.08x  1.87x        1.33x 1.00x      2.67 ns
            copy 7-bit character    24.37x 14.27x        2.68x 1.00x      0.19 ns
            copy 8-bit character     3.13x  2.18x        1.35x 1.00x      1.65 ns
            copy 11-bit character    4.65x  3.37x        2.28x 1.00x      1.28 ns
            copy 16-bit character    3.38x  2.56x        2.24x 1.00x      1.99 ns
            copy 21-bit character    3.25x  2.87x        2.67x 1.00x      2.53 ns
            7-in-16-bit character   10.82x  3.89x        2.51x 1.00x      0.52 ns
            7-in-32-bit character   12.40x  5.38x        1.31x 1.00x      0.56 ns
            11-in-32-bit character   4.57x  2.52x        1.00x 1.03x      1.63 ns
            16-in-32-bit character   3.60x  2.21x        1.00x 1.45x      2.13 ns
            double quote escape      1.45x  1.09x        1.08x 1.00x      2.40 ns
            backslash escape         1.53x  1.05x        1.05x 1.00x      2.40 ns
            character escape         1.42x  1.55x        1.00x 1.15x      2.10 ns
            7-bit escape             3.17x  2.79x        1.00x 1.40x      1.95 ns
            null                    11.30x  4.02x        1.24x 1.00x      4.12 ns
            boolean                 10.83x  4.11x        1.42x 1.00x      4.45 ns
            empty string            16.43x  4.54x        1.61x 1.00x      4.83 ns
            zero float              26.37x  5.57x        2.33x 1.00x      4.26 ns
            fixed-point float        6.60x  2.13x        1.28x 1.00x     18.59 ns
            scientific float        15.13x  2.05x        1.66x 1.00x     20.54 ns
            minimum float           25.47x  2.23x        1.25x 1.00x     23.79 ns
            maximum float          112.47x  3.32x        1.71x 1.00x     17.74 ns
            zero integer            29.40x  6.62x        3.10x 1.00x      3.15 ns
            32-bit (+) integer      12.22x  3.25x        1.88x 1.00x      9.41 ns
            32-bit (-) integer      11.65x  3.16x        1.90x 1.00x      9.40 ns
            64-bit (+) integer       7.74x  2.53x        1.47x 1.00x     17.60 ns
            64-bit (-) integer       7.77x  2.30x        1.50x 1.00x     17.56 ns
            >64-bit (+) integer      1.20x  1.00x   [#e1]_ DNF 1.37x    119.96 ns
            >64-bit (-) integer      1.32x  1.25x   [#e1]_ DNF 1.00x    101.77 ns
            empty list               7.24x  4.20x        1.05x 1.00x      7.30 ns
            non-empty list          14.76x  3.89x        1.00x 1.12x     11.35 ns
            empty dictionary         7.61x  4.60x        1.04x 1.00x      6.86 ns
            non-empty dictionary    19.75x  4.45x        1.42x 1.00x     16.72 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         22.28x  5.93x        2.82x 1.00x      0.19 ns
            8-bit character          7.52x  2.82x        1.00x 2.19x      0.70 ns
            11-bit character         3.17x  2.02x        1.00x 1.04x      1.57 ns
            16-bit character         3.63x  2.53x        1.00x 1.38x      1.60 ns
            21-bit character         2.53x  1.56x        1.24x 1.00x      2.89 ns
            copy 7-bit character    23.14x 14.51x        2.87x 1.00x      0.18 ns
            copy 8-bit character     3.50x  2.52x        1.43x 1.00x      1.53 ns
            copy 11-bit character    3.04x  3.28x        1.82x 1.00x      1.64 ns
            copy 16-bit character    2.63x  2.74x        1.91x 1.00x      2.21 ns
            copy 21-bit character    2.52x  2.36x        2.36x 1.00x      2.90 ns
            7-in-16-bit character    8.31x  4.53x        2.43x 1.00x      0.54 ns
            7-in-32-bit character    9.33x  5.07x        1.21x 1.00x      0.61 ns
            11-in-32-bit character   3.82x  2.16x        1.01x 1.00x      1.69 ns
            16-in-32-bit character   3.16x  1.84x        1.00x 1.55x      2.14 ns
            double quote escape      1.83x  1.35x        1.00x 1.32x      2.07 ns
            backslash escape         2.37x  1.20x        1.36x 1.00x      2.36 ns
            character escape         1.70x  1.32x        1.54x 1.00x      2.39 ns
            7-bit escape             3.09x  3.13x        1.00x 1.47x      1.83 ns
            null                     8.59x  4.17x        1.00x 1.03x      4.85 ns
            boolean                  9.76x  4.59x        1.20x 1.00x      5.21 ns
            empty string            21.38x  7.45x        1.66x 1.00x      4.52 ns
            zero float              32.07x  7.63x        2.67x 1.00x      3.60 ns
            fixed-point float        6.99x  2.42x        1.26x 1.00x     18.88 ns
            scientific float        14.31x  2.21x        1.62x 1.00x     20.84 ns
            minimum float           22.55x  2.29x        1.16x 1.00x     23.93 ns
            maximum float          114.86x  3.03x        1.65x 1.00x     18.27 ns
            zero integer            36.05x  7.87x        3.84x 1.00x      2.69 ns
            32-bit (+) integer      12.55x  3.23x        1.90x 1.00x      9.13 ns
            32-bit (-) integer      12.95x  3.45x        1.94x 1.00x      9.20 ns
            64-bit (+) integer       7.66x  2.75x        1.43x 1.00x     17.75 ns
            64-bit (-) integer       7.89x  2.50x        1.47x 1.00x     17.59 ns
            >64-bit (+) integer      1.02x  1.00x   [#f1]_ DNF 1.24x    127.44 ns
            >64-bit (-) integer      1.33x  1.24x   [#f1]_ DNF 1.00x     98.51 ns
            empty list               8.68x  5.57x        1.00x 1.20x      6.11 ns
            non-empty list          13.86x  4.33x        1.04x 1.00x     11.48 ns
            empty dictionary         8.13x  5.69x        1.00x 1.09x      6.31 ns
            non-empty dictionary    16.03x  4.21x        1.09x 1.00x     20.24 ns
            ====================== ======= ====== ============ ===== ============

Encoding JSON incrementally
---------------------------

.. versionadded:: 2.7

Measures the time to encode a fresh object as compact Unicode :class:`str`
chunks.

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.230}*{5}{>{\raggedleft\arraybackslash}\Y{.154}}
    .. table::
        :class: longtable r2 r3 r4 r5 r6

        ====================== ====== ====== ============ ========= ============
        case                     json jsonyx fastsimdjson rapidjson fastest time
        ====================== ====== ====== ============ ========= ============
        7-bit character         5.29x  1.05x        1.00x     3.16x      0.71 ns
        8-bit character         5.08x  1.00x        1.11x    10.21x      0.64 ns
        11-bit character        5.72x  1.50x        1.00x     9.29x      0.76 ns
        16-bit character        5.62x  1.50x        1.00x    12.71x      0.77 ns
        21-bit character        6.30x  1.00x        1.12x    18.31x      0.77 ns
        copy 7-bit character    2.48x  1.53x        1.00x     1.41x      1.50 ns
        copy 8-bit character    1.26x  1.00x        1.45x     2.53x      2.56 ns
        copy 11-bit character   1.35x  1.00x        1.46x     2.20x      3.17 ns
        copy 16-bit character   1.36x  1.00x        1.86x     3.05x      3.16 ns
        copy 21-bit character   1.38x  1.00x        2.31x     3.99x      3.53 ns
        7-in-16-bit character   6.21x  1.32x        1.00x     3.83x      0.77 ns
        7-in-32-bit character   6.43x  1.06x        1.00x     3.82x      0.85 ns
        11-in-32-bit character  6.49x  1.00x        1.11x     9.73x      0.77 ns
        16-in-32-bit character  6.47x  1.00x        1.11x    13.63x      0.77 ns
        double quote escape     1.42x  1.00x        1.35x     3.22x      2.02 ns
        backslash escape        1.39x  1.00x        1.46x     3.48x      1.87 ns
        character escape        1.37x  1.00x        1.22x     2.88x      2.25 ns
        7-bit escape            1.38x  1.00x        1.31x     4.99x      3.16 ns
        null                   21.90x 10.52x        1.00x     1.74x      9.49 ns
        boolean                21.26x  9.42x        1.00x     1.76x     10.68 ns
        empty string           14.24x 12.23x        1.00x     1.48x     15.72 ns
        zero float             32.68x  9.66x        1.00x     6.22x     15.20 ns
        fixed-point float      18.36x  5.73x        1.00x     3.99x     28.28 ns
        scientific float       26.58x  6.12x        1.00x    11.20x     27.09 ns
        minimum float          29.36x  5.34x        1.00x    16.76x     32.47 ns
        maximum float          84.60x  5.95x        1.00x    71.32x     28.25 ns
        zero integer           20.88x  6.94x        1.00x     3.44x     15.95 ns
        32-bit (+) integer     17.99x  7.44x        1.00x     5.16x     20.08 ns
        32-bit (-) integer     17.96x  7.43x        1.00x     5.23x     20.10 ns
        64-bit (+) integer     15.77x  6.37x        1.00x     5.68x     24.33 ns
        64-bit (-) integer     14.69x  5.92x        1.00x     5.63x     26.09 ns
        >64-bit (+) integer     3.58x  1.93x        1.00x     1.43x    111.12 ns
        >64-bit (-) integer     3.53x  1.91x        1.00x     1.46x    112.28 ns
        empty list             27.21x  7.45x        1.00x     1.03x     21.67 ns
        non-empty list         35.17x  6.80x        1.00x     1.13x     32.01 ns
        empty dictionary       35.91x  8.07x        1.00x     1.48x     20.50 ns
        non-empty dictionary   31.49x  8.34x        1.00x     1.30x     50.63 ns
        ====================== ====== ====== ============ ========= ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.26x  1.38x        1.00x     3.03x      0.70 ns
            8-bit character         4.58x  1.59x        1.00x     9.84x      0.71 ns
            11-bit character        6.59x  1.00x        1.30x    12.66x      0.59 ns
            16-bit character        6.46x  1.00x        1.30x    19.19x      0.59 ns
            21-bit character        8.17x  1.00x        1.28x    21.03x      0.67 ns
            copy 7-bit character    2.53x  1.71x        1.00x     1.46x      1.47 ns
            copy 8-bit character    1.22x  1.00x        1.36x     2.68x      2.66 ns
            copy 11-bit character   1.71x  1.00x        2.15x     3.35x      2.23 ns
            copy 16-bit character   1.72x  1.00x        2.62x     5.13x      2.22 ns
            copy 21-bit character   1.86x  1.00x        2.37x     4.44x      3.21 ns
            7-in-16-bit character   5.93x  1.00x        1.00x     3.93x      0.77 ns
            7-in-32-bit character   7.37x  1.00x        1.08x     4.34x      0.80 ns
            11-in-32-bit character  9.66x  1.00x        1.28x    11.08x      0.67 ns
            16-in-32-bit character  8.31x  1.00x        1.28x    16.48x      0.67 ns
            double quote escape     1.42x  1.00x        1.21x     3.08x      2.26 ns
            backslash escape        1.53x  1.00x        1.36x     3.49x      2.01 ns
            character escape        1.64x  1.00x        1.36x     3.46x      2.02 ns
            7-bit escape            1.59x  1.00x        1.29x     4.96x      3.24 ns
            null                   19.24x  9.88x        1.00x     1.65x      9.95 ns
            boolean                19.47x  9.30x        1.00x     1.83x     10.64 ns
            empty string           12.38x 11.86x        1.00x     1.29x     16.32 ns
            zero float             28.86x  8.73x        1.00x     5.61x     16.49 ns
            fixed-point float      17.54x  5.67x        1.00x     3.83x     28.11 ns
            scientific float       26.09x  5.93x        1.00x    11.51x     27.18 ns
            minimum float          31.04x  5.30x        1.00x    18.64x     32.51 ns
            maximum float          84.50x  5.61x        1.00x    71.55x     28.83 ns
            zero integer           20.56x  7.03x        1.00x     4.20x     15.70 ns
            32-bit (+) integer     17.11x  7.14x        1.00x     5.33x     20.67 ns
            32-bit (-) integer     17.14x  7.06x        1.00x     5.39x     20.89 ns
            64-bit (+) integer     13.82x  5.79x        1.00x     5.44x     26.95 ns
            64-bit (-) integer     13.28x  5.48x        1.00x     5.28x     28.34 ns
            >64-bit (+) integer     3.10x  1.82x        1.00x     1.29x    123.83 ns
            >64-bit (-) integer     3.11x  1.83x        1.00x     1.32x    123.43 ns
            empty list             26.04x  7.29x        1.05x     1.00x     22.20 ns
            non-empty list         33.79x  6.64x        1.00x     1.13x     32.94 ns
            empty dictionary       29.51x  7.30x        1.00x     1.35x     22.26 ns
            non-empty dictionary   28.18x  8.03x        1.00x     1.25x     52.41 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.42x  1.00x        1.00x     2.56x      0.73 ns
            8-bit character         5.52x  1.00x        1.11x    10.53x      0.63 ns
            11-bit character        5.63x  1.50x        1.00x     9.27x      0.76 ns
            16-bit character        5.60x  1.49x        1.00x    16.28x      0.77 ns
            21-bit character        6.55x  1.00x        1.11x    22.59x      0.77 ns
            copy 7-bit character    2.66x  1.54x        1.00x     1.27x      1.49 ns
            copy 8-bit character    1.35x  1.00x        1.49x     2.61x      2.57 ns
            copy 11-bit character   1.36x  1.00x        1.48x     2.24x      3.17 ns
            copy 16-bit character   1.35x  1.00x        1.87x     3.98x      3.17 ns
            copy 21-bit character   1.43x  1.00x        2.35x     4.94x      3.53 ns
            7-in-16-bit character   5.85x  1.29x        1.00x     3.87x      0.78 ns
            7-in-32-bit character   6.61x  1.06x        1.00x     3.72x      0.85 ns
            11-in-32-bit character  6.70x  1.00x        1.11x    10.60x      0.77 ns
            16-in-32-bit character  6.71x  1.00x        1.11x    17.39x      0.77 ns
            double quote escape     1.67x  1.00x        1.36x     3.21x      2.02 ns
            backslash escape        1.89x  1.00x        1.60x     3.65x      1.88 ns
            character escape        1.70x  1.00x        1.32x     2.67x      2.43 ns
            7-bit escape            1.34x  1.00x        1.40x     5.73x      3.70 ns
            null                   17.00x  9.97x        1.00x     2.01x      9.01 ns
            boolean                17.99x  9.73x        1.00x     2.17x      9.30 ns
            empty string           10.92x 11.86x        1.00x     1.65x     14.77 ns
            zero float             28.78x  8.45x        1.00x     6.07x     14.95 ns
            fixed-point float      16.25x  5.08x        1.00x     3.87x     27.75 ns
            scientific float       24.29x  5.32x        1.00x    11.38x     27.09 ns
            minimum float          26.73x  4.54x        1.00x    16.43x     33.45 ns
            maximum float          78.15x  4.56x        1.00x    69.31x     31.85 ns
            zero integer           17.45x  6.71x        1.00x     4.02x     15.30 ns
            32-bit (+) integer     14.60x  6.64x        1.00x     4.72x     20.36 ns
            32-bit (-) integer     14.87x  6.89x        1.00x     4.97x     19.90 ns
            64-bit (+) integer     12.95x  6.07x        1.00x     5.46x     23.77 ns
            64-bit (-) integer     11.50x  5.53x        1.00x     5.08x     26.26 ns
            >64-bit (+) integer     3.16x  1.90x        1.00x     1.40x    100.28 ns
            >64-bit (-) integer     3.27x  1.97x        1.00x     1.48x     97.57 ns
            empty list             19.64x  6.49x        1.00x     1.05x     22.85 ns
            non-empty list         27.29x  6.31x        1.00x     1.31x     31.40 ns
            empty dictionary       25.00x  6.99x        1.00x     1.43x     21.17 ns
            non-empty dictionary   24.47x  7.34x        1.00x     1.35x     52.07 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         3.05x  1.05x        1.00x     2.55x      0.71 ns
            8-bit character         3.21x  1.00x        1.11x    11.13x      0.64 ns
            11-bit character        5.00x  1.50x        1.00x     9.57x      0.77 ns
            16-bit character        4.97x  1.49x        1.00x    16.29x      0.77 ns
            21-bit character        6.31x  1.00x        1.11x    21.31x      0.77 ns
            copy 7-bit character    1.42x  1.52x        1.00x     1.19x      1.51 ns
            copy 8-bit character    1.00x  1.30x        1.87x     3.58x      1.97 ns
            copy 11-bit character   1.20x  1.00x        1.49x     2.31x      3.17 ns
            copy 16-bit character   1.20x  1.00x        1.89x     3.97x      3.16 ns
            copy 21-bit character   1.28x  1.00x        2.13x     4.63x      3.53 ns
            7-in-16-bit character   4.71x  1.30x        1.00x     3.76x      0.76 ns
            7-in-32-bit character   5.25x  1.06x        1.00x     3.66x      0.85 ns
            11-in-32-bit character  6.32x  1.00x        1.11x     9.64x      0.77 ns
            16-in-32-bit character  6.46x  1.00x        1.11x    17.12x      0.77 ns
            double quote escape     1.05x  1.00x        1.36x     3.11x      2.02 ns
            backslash escape        1.44x  1.00x        1.82x     3.35x      1.88 ns
            character escape        1.25x  1.00x        1.21x     2.80x      2.25 ns
            7-bit escape            1.08x  1.00x        1.29x     5.11x      3.17 ns
            null                   18.21x 11.55x        1.00x     2.10x      8.47 ns
            boolean                21.39x 10.88x        1.00x     2.17x      8.97 ns
            empty string           12.45x 13.63x        1.00x     1.62x     13.77 ns
            zero float             27.80x  8.41x        1.00x     6.18x     15.43 ns
            fixed-point float      16.00x  5.26x        1.00x     4.09x     28.02 ns
            scientific float       24.46x  5.39x        1.00x    11.55x     27.07 ns
            minimum float          27.18x  4.83x        1.00x    17.12x     32.23 ns
            maximum float          87.41x  5.35x        1.00x    76.80x     28.09 ns
            zero integer           20.31x  7.51x        1.00x     5.43x     13.90 ns
            32-bit (+) integer     17.37x  7.63x        1.00x     5.83x     18.26 ns
            32-bit (-) integer     17.00x  7.68x        1.00x     5.95x     18.29 ns
            64-bit (+) integer     14.03x  6.53x        1.00x     6.20x     22.87 ns
            64-bit (-) integer     12.55x  5.71x        1.00x     5.81x     26.01 ns
            >64-bit (+) integer     2.82x  1.80x        1.00x     1.36x    123.43 ns
            >64-bit (-) integer     2.97x  2.32x        1.00x     1.41x    122.64 ns
            empty list             21.90x  7.47x        1.00x     1.05x     23.20 ns
            non-empty list         31.96x  7.57x        1.00x     1.28x     30.53 ns
            empty dictionary       27.22x  7.76x        1.00x     1.39x     20.13 ns
            non-empty dictionary   26.99x  7.93x        1.00x     1.33x     49.97 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         6.46x  1.07x        1.00x     2.61x      0.69 ns
            8-bit character         6.96x  1.00x        1.21x    11.46x      0.57 ns
            11-bit character        6.75x  1.00x        1.20x    11.07x      0.64 ns
            16-bit character        6.74x  1.00x        1.19x    18.94x      0.64 ns
            21-bit character        5.44x  1.21x        1.00x    17.22x      0.96 ns
            copy 7-bit character    3.06x  1.58x        1.00x     1.24x      1.44 ns
            copy 8-bit character    1.84x  1.00x        1.68x     3.07x      2.14 ns
            copy 11-bit character   1.90x  1.00x        2.02x     3.11x      2.27 ns
            copy 16-bit character   1.89x  1.00x        2.58x     5.40x      2.26 ns
            copy 21-bit character   1.52x  1.00x        2.23x     4.84x      3.44 ns
            7-in-16-bit character   6.21x  1.03x        1.00x     3.33x      0.77 ns
            7-in-32-bit character   6.07x  1.08x        1.00x     2.92x      0.96 ns
            11-in-32-bit character  5.59x  1.20x        1.00x     8.11x      0.96 ns
            16-in-32-bit character  5.56x  1.20x        1.00x    12.92x      0.96 ns
            double quote escape     1.68x  1.00x        1.64x     3.76x      1.82 ns
            backslash escape        2.00x  1.00x        1.68x     4.09x      1.69 ns
            character escape        1.06x  1.00x        1.11x     2.70x      2.58 ns
            7-bit escape            1.64x  1.00x        1.34x     5.16x      3.30 ns
            null                   20.70x  9.27x        1.00x     1.77x      9.72 ns
            boolean                21.02x  8.60x        1.00x     1.87x     10.52 ns
            empty string           14.14x 11.65x        1.00x     1.45x     15.28 ns
            zero float             27.69x  7.22x        1.00x     5.13x     16.68 ns
            fixed-point float      15.98x  4.63x        1.00x     3.31x     30.01 ns
            scientific float       23.94x  4.99x        1.00x    10.43x     27.51 ns
            minimum float          31.16x  4.59x        1.00x    18.51x     31.82 ns
            maximum float          82.66x  4.68x        1.00x    69.28x     29.45 ns
            zero integer           20.12x  6.02x        1.00x     3.75x     16.18 ns
            32-bit (+) integer     15.83x  6.12x        1.00x     4.52x     21.58 ns
            32-bit (-) integer     15.69x  6.00x        1.00x     4.55x     22.02 ns
            64-bit (+) integer     13.93x  5.37x        1.00x     4.97x     26.36 ns
            64-bit (-) integer     14.75x  5.32x        1.00x     4.98x     26.48 ns
            >64-bit (+) integer     3.55x  1.80x        1.00x     1.49x    105.49 ns
            >64-bit (-) integer     3.74x  1.88x        1.00x     1.41x    101.21 ns
            empty list             24.91x  6.20x        1.04x     1.00x     22.87 ns
            non-empty list         32.46x  5.80x        1.00x     1.13x     32.41 ns
            empty dictionary       26.12x  5.80x        1.00x     1.34x     24.22 ns
            non-empty dictionary   29.15x  7.01x        1.00x     1.23x     56.23 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.90x  1.08x        1.00x     2.61x      0.69 ns
            8-bit character         6.61x  1.00x        1.09x    10.54x      0.64 ns
            11-bit character        4.43x  1.49x        1.00x     9.41x      0.77 ns
            16-bit character        4.35x  1.49x        1.00x    16.25x      0.77 ns
            21-bit character        6.34x  1.00x        1.42x    24.70x      0.67 ns
            copy 7-bit character    2.60x  1.45x        1.00x     1.14x      1.58 ns
            copy 8-bit character    1.64x  1.00x        1.43x     2.61x      2.56 ns
            copy 11-bit character   1.05x  1.00x        1.51x     2.27x      3.17 ns
            copy 16-bit character   1.05x  1.00x        1.84x     3.96x      3.17 ns
            copy 21-bit character   1.43x  1.00x        2.58x     5.59x      2.97 ns
            7-in-16-bit character   4.67x  1.30x        1.00x     3.40x      0.77 ns
            7-in-32-bit character   4.75x  1.00x        1.06x     3.44x      0.90 ns
            11-in-32-bit character  6.37x  1.00x        1.43x    11.75x      0.67 ns
            16-in-32-bit character  6.36x  1.00x        1.44x    18.88x      0.67 ns
            double quote escape     1.68x  1.00x        1.34x     3.36x      2.01 ns
            backslash escape        2.36x  1.00x        1.46x     3.58x      1.88 ns
            character escape        1.63x  1.00x        1.19x     2.98x      2.26 ns
            7-bit escape            1.46x  1.00x        1.29x     5.15x      3.18 ns
            null                   25.89x 10.15x        1.00x     1.64x      9.85 ns
            boolean                27.23x  9.78x        1.00x     1.81x     10.19 ns
            empty string           18.53x 14.19x        1.00x     1.55x     14.18 ns
            zero float             38.24x  8.56x        1.00x     5.20x     15.51 ns
            fixed-point float      21.20x  5.27x        1.00x     3.35x     29.06 ns
            scientific float       29.66x  5.78x        1.00x    10.23x     26.45 ns
            minimum float          32.51x  5.07x        1.00x    16.30x     31.81 ns
            maximum float          94.95x  5.50x        1.00x    76.96x     27.55 ns
            zero integer           24.18x  6.86x        1.00x     3.91x     16.04 ns
            32-bit (+) integer     20.32x  7.15x        1.00x     4.67x     19.99 ns
            32-bit (-) integer     19.78x  7.04x        1.00x     4.72x     20.51 ns
            64-bit (+) integer     16.60x  5.95x        1.00x     4.98x     25.33 ns
            64-bit (-) integer     16.46x  5.89x        1.00x     5.00x     25.56 ns
            >64-bit (+) integer     4.30x  1.99x        1.00x     1.38x     99.58 ns
            >64-bit (-) integer     4.26x  1.97x        1.00x     1.38x    100.48 ns
            empty list             32.55x  7.18x        1.00x     1.00x     22.88 ns
            non-empty list         40.53x  6.96x        1.00x     1.13x     32.22 ns
            empty dictionary       37.43x  7.49x        1.00x     1.36x     22.03 ns
            non-empty dictionary   38.78x  8.21x        1.00x     1.26x     51.54 ns
            ====================== ====== ====== ============ ========= ============

Decoding JSON
-------------

Measures the time to decode :class:`bytes` (compact UTF-8 if not specified).

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.230}*{5}{>{\raggedleft\arraybackslash}\Y{.154}}
    .. table::
        :class: longtable r2 r3 r4 r5 r6

        ====================== ====== ====== ============ ========== ============
        case                     json jsonyx fastsimdjson      rjson fastest time
        ====================== ====== ====== ============ ========== ============
        outer space            37.69x 10.26x        1.00x      1.38x      0.10 ns
        inner space             7.68x 10.14x        1.00x      1.27x      0.10 ns
        7-bit character         5.64x  4.18x        1.64x      1.00x      0.34 ns
        8-bit character         2.09x  1.80x        1.00x      1.07x      1.69 ns
        11-bit character        2.73x  2.12x        1.00x      1.04x      1.58 ns
        16-bit character        3.60x  2.95x        1.40x      1.00x      1.52 ns
        21-bit character        2.43x  1.96x        1.31x      1.00x      3.08 ns
        copy 7-bit character    3.37x  2.69x        1.00x      1.19x      0.56 ns
        copy 8-bit character    2.09x  1.80x        1.00x      1.65x      1.70 ns
        copy 11-bit character   3.16x  2.12x        1.00x      1.74x      1.57 ns
        copy 16-bit character   2.57x  2.09x        1.00x      1.38x      2.14 ns
        copy 21-bit character   1.83x  1.49x        1.00x      1.01x      4.05 ns
        7-in-16-bit character   7.93x  4.39x        1.60x      1.00x      0.66 ns
        7-in-32-bit character   3.04x  1.95x        1.11x      1.00x      1.28 ns
        11-in-32-bit character  4.36x  2.64x        1.00x      1.22x      1.67 ns
        16-in-32-bit character  3.28x  2.65x        1.00x      1.13x      2.25 ns
        utf-8-sig character     3.54x  2.65x        1.07x      1.00x      0.54 ns
        utf-16le character      1.58x  1.00x        2.11x      1.85x      1.79 ns
        utf-16be character      1.49x  1.00x        2.00x      1.77x      1.95 ns
        utf-32le character      1.45x  1.00x        2.80x      2.32x      3.17 ns
        utf-32be character      1.38x  1.00x        2.55x      2.12x      3.71 ns
        double quote escape     5.94x  4.95x        1.00x      3.93x      1.23 ns
        backslash escape        5.63x  4.54x        1.00x      2.23x      1.31 ns
        character escape        5.78x  4.60x        1.00x      2.29x      1.32 ns
        7-bit escape            4.21x  3.83x        1.00x      1.60x      3.38 ns
        8-bit escape            3.60x  3.36x        1.00x      2.33x      3.93 ns
        11-bit escape           3.23x  2.92x        1.00x      1.68x      4.66 ns
        16-bit escape           3.15x  2.94x        1.00x      1.72x      4.75 ns
        21-bit escape           2.99x  2.68x        1.00x      1.60x      8.95 ns
        null                    2.88x  3.67x        1.00x      1.51x      7.66 ns
        boolean                 2.60x  3.54x        1.00x      1.22x      8.18 ns
        empty string            2.44x  2.80x        1.00x      1.34x     12.74 ns
        zero float              2.45x  1.90x        1.06x      1.00x     42.44 ns
        fixed-point float       2.37x  1.79x        1.00x      1.02x     43.53 ns
        scientific float        2.57x  1.85x        1.02x      1.00x     42.80 ns
        minimum float           8.94x  1.92x        1.00x      1.02x     45.81 ns
        <minimum float         12.50x  1.87x        1.00x      1.09x     46.66 ns
        maximum float           8.09x  2.55x        1.00x      1.01x     54.13 ns
        >maximum float          4.82x  1.00x [#a2]_ 4.86x [#a3]_ DNF    135.07 ns
        zero integer            4.38x  2.47x        1.04x      1.00x     14.79 ns
        32-bit (+) integer      2.59x  1.74x        1.04x      1.00x     44.28 ns
        32-bit (-) integer      2.53x  1.64x        1.02x      1.00x     47.12 ns
        64-bit (+) integer      2.73x  1.61x        1.00x      1.24x     66.80 ns
        64-bit (-) integer      1.62x  1.26x        1.00x      1.41x    106.87 ns
        >64-bit (+) integer     1.47x  1.26x        1.00x      1.75x    108.80 ns
        >64-bit (-) integer     1.44x  1.23x        1.00x      1.44x    110.50 ns
        empty list              1.22x  1.31x        1.01x      1.00x     61.57 ns
        non-empty list          1.38x  1.60x        1.07x      1.00x     81.03 ns
        empty dictionary        1.22x  1.30x        1.00x      1.00x     65.93 ns
        non-empty dictionary    1.29x  1.32x        1.00x      1.08x    148.82 ns
        ====================== ====== ====== ============ ========== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            35.13x 11.08x        1.00x      1.31x      0.10 ns
            inner space            13.00x 10.58x        1.00x      1.32x      0.10 ns
            7-bit character         5.69x  2.72x        1.87x      1.00x      0.35 ns
            8-bit character         2.06x  1.49x        1.00x      1.23x      1.71 ns
            11-bit character        3.14x  2.37x        1.00x      1.06x      1.59 ns
            16-bit character        3.89x  3.17x        1.31x      1.00x      1.70 ns
            21-bit character        2.47x  2.05x        1.19x      1.00x      3.39 ns
            copy 7-bit character    3.34x  1.67x        1.00x      1.63x      0.57 ns
            copy 8-bit character    2.07x  1.52x        1.00x      1.94x      1.71 ns
            copy 11-bit character   3.12x  2.36x        1.00x      1.80x      1.60 ns
            copy 16-bit character   2.95x  2.42x        1.00x      1.76x      2.25 ns
            copy 21-bit character   2.13x  1.75x        1.00x      1.47x      3.94 ns
            7-in-16-bit character   4.66x  3.11x        1.00x      1.49x      0.76 ns
            7-in-32-bit character   2.04x  1.43x        1.06x      1.00x      2.15 ns
            11-in-32-bit character  4.14x  3.40x        1.00x      1.75x      1.62 ns
            16-in-32-bit character  3.81x  3.20x        1.00x      1.28x      2.38 ns
            utf-8-sig character     3.39x  1.70x        1.00x      1.18x      0.56 ns
            utf-16le character      1.69x  1.00x        2.07x      1.88x      1.79 ns
            utf-16be character      1.63x  1.00x        2.05x      1.82x      1.90 ns
            utf-32le character      1.33x  1.00x        2.04x      1.78x      4.58 ns
            utf-32be character      1.38x  1.00x        2.18x      1.87x      4.09 ns
            double quote escape     6.85x  4.18x        1.00x      2.71x      1.26 ns
            backslash escape        6.80x  4.08x        1.00x      2.46x      1.33 ns
            character escape        6.48x  4.38x        1.00x      2.44x      1.33 ns
            7-bit escape            4.83x  3.83x        1.00x      1.59x      3.59 ns
            8-bit escape            4.48x  3.39x        1.00x      2.20x      3.97 ns
            11-bit escape           3.71x  2.92x        1.00x      1.61x      4.91 ns
            16-bit escape           3.71x  2.91x        1.00x      1.73x      4.96 ns
            21-bit escape           3.35x  2.72x        1.00x      1.62x      9.45 ns
            null                    2.63x  3.03x        1.00x      1.43x      8.27 ns
            boolean                 2.45x  3.04x        1.00x      1.16x      9.10 ns
            empty string            2.66x  2.53x        1.00x      1.14x     15.22 ns
            zero float              2.35x  1.71x        1.00x      1.01x     46.38 ns
            fixed-point float       2.53x  1.68x        1.06x      1.00x     43.52 ns
            scientific float        2.79x  1.85x        1.09x      1.00x     42.05 ns
            minimum float          10.61x  1.88x        1.02x      1.00x     46.17 ns
            <minimum float         15.31x  1.79x        1.00x      1.02x     47.25 ns
            maximum float           9.14x  2.64x        1.00x      1.03x     55.65 ns
            >maximum float          5.39x  1.00x [#b2]_ 5.40x [#b3]_ DNF    144.70 ns
            zero integer            4.29x  2.18x        1.07x      1.00x     14.82 ns
            32-bit (+) integer      2.35x  1.67x        1.02x      1.00x     45.74 ns
            32-bit (-) integer      2.39x  1.77x        1.02x      1.00x     45.37 ns
            64-bit (+) integer      2.48x  1.54x        1.00x      1.18x     59.49 ns
            64-bit (-) integer      1.35x  1.26x        1.00x      1.34x    109.33 ns
            >64-bit (+) integer     1.28x  1.21x        1.00x      1.73x    123.04 ns
            >64-bit (-) integer     1.32x  1.37x        1.00x      1.34x    114.60 ns
            empty list              1.21x  1.24x        1.00x      1.02x     64.11 ns
            non-empty list          1.41x  1.55x        1.07x      1.00x     82.30 ns
            empty dictionary        1.13x  1.24x        1.00x      1.01x     66.30 ns
            non-empty dictionary    1.28x  1.27x        1.00x      1.04x    151.82 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            32.23x 10.12x        1.00x      1.30x      0.10 ns
            inner space             7.64x 10.10x        1.00x      1.30x      0.10 ns
            7-bit character         5.15x  2.54x        1.57x      1.00x      0.37 ns
            8-bit character         2.25x  1.67x        1.00x      1.41x      1.68 ns
            11-bit character        2.56x  2.23x        1.00x      1.23x      1.59 ns
            16-bit character        2.75x  2.51x        1.14x      1.00x      1.88 ns
            21-bit character        1.90x  1.77x        1.02x      1.00x      3.91 ns
            copy 7-bit character    3.41x  1.68x        1.00x      1.39x      0.56 ns
            copy 8-bit character    2.08x  1.63x        1.00x      1.79x      1.94 ns
            copy 11-bit character   2.85x  2.48x        1.00x      1.69x      1.58 ns
            copy 16-bit character   2.55x  2.29x        1.00x      1.45x      2.20 ns
            copy 21-bit character   1.94x  1.80x        1.00x      1.38x      3.86 ns
            7-in-16-bit character   4.45x  3.65x        1.08x      1.00x      0.64 ns
            7-in-32-bit character   1.57x  1.34x        1.00x      1.00x      2.22 ns
            11-in-32-bit character  3.40x  3.21x        1.00x      1.45x      1.72 ns
            16-in-32-bit character  3.18x  2.92x        1.00x      1.52x      2.38 ns
            utf-8-sig character     3.58x  1.72x        1.09x      1.00x      0.58 ns
            utf-16le character      1.25x  1.00x        2.06x      2.09x      1.89 ns
            utf-16be character      1.26x  1.00x        1.95x      1.89x      2.15 ns
            utf-32le character      1.01x  1.00x        2.30x      2.11x      4.47 ns
            utf-32be character      1.16x  1.00x        2.62x      2.35x      3.78 ns
            double quote escape     5.98x  5.00x        1.00x      3.45x      1.31 ns
            backslash escape        5.22x  4.53x        1.00x      2.96x      1.56 ns
            character escape        4.80x  4.72x        1.00x      3.11x      1.46 ns
            7-bit escape            3.62x  3.49x        1.00x      1.76x      4.14 ns
            8-bit escape            2.88x  2.94x        1.00x      1.95x      5.04 ns
            11-bit escape           3.01x  3.12x        1.00x      1.81x      5.00 ns
            16-bit escape           2.49x  2.49x        1.00x      1.51x      6.17 ns
            21-bit escape           2.68x  2.55x        1.00x      1.57x     10.29 ns
            null                    2.44x  2.83x        1.00x      1.20x      9.60 ns
            boolean                 2.37x  2.91x        1.00x      1.18x      9.89 ns
            empty string            2.23x  2.42x        1.00x      1.09x     14.60 ns
            zero float              2.47x  1.74x        1.03x      1.00x     42.17 ns
            fixed-point float       2.33x  1.73x        1.00x      1.03x     42.69 ns
            scientific float        2.69x  1.91x        1.01x      1.00x     41.88 ns
            minimum float           9.77x  1.86x        1.00x      1.01x     45.46 ns
            <minimum float         14.45x  1.91x        1.00x      1.07x     44.25 ns
            maximum float           9.83x  2.48x        1.00x      1.09x     51.64 ns
            >maximum float          5.71x  1.00x [#c2]_ 5.72x [#c3]_ DNF    127.33 ns
            zero integer            4.45x  2.44x        1.00x      1.15x     14.92 ns
            32-bit (+) integer      2.36x  1.72x        1.00x      1.05x     42.67 ns
            32-bit (-) integer      2.49x  1.77x        1.06x      1.00x     43.95 ns
            64-bit (+) integer      2.67x  1.78x        1.00x      1.09x     60.22 ns
            64-bit (-) integer      1.34x  1.22x        1.00x      1.38x    110.32 ns
            >64-bit (+) integer     1.35x  1.17x        1.00x      1.63x    112.50 ns
            >64-bit (-) integer     1.37x  1.21x        1.00x      1.30x    112.30 ns
            empty list              1.24x  1.36x        1.04x      1.00x     61.71 ns
            non-empty list          1.44x  1.63x        1.11x      1.00x     78.62 ns
            empty dictionary        1.20x  1.30x        1.00x      1.00x     64.49 ns
            non-empty dictionary    1.26x  1.29x        1.00x      1.06x    154.97 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            27.29x  8.92x        1.00x      1.31x      0.10 ns
            inner space            12.19x  9.76x        1.00x      1.32x      0.10 ns
            7-bit character         5.08x  2.44x        1.53x      1.00x      0.36 ns
            8-bit character         2.34x  1.79x        1.00x      1.38x      1.71 ns
            11-bit character        2.70x  1.95x        1.00x      1.22x      1.62 ns
            16-bit character        3.34x  2.71x        1.18x      1.00x      1.91 ns
            21-bit character        2.02x  1.70x        1.00x      1.01x      3.89 ns
            copy 7-bit character    3.18x  1.51x        1.00x      1.55x      0.58 ns
            copy 8-bit character    2.37x  1.81x        1.00x      1.83x      1.70 ns
            copy 11-bit character   2.74x  2.03x        1.00x      1.68x      1.59 ns
            copy 16-bit character   2.88x  2.32x        1.00x      1.40x      2.25 ns
            copy 21-bit character   1.94x  1.58x        1.00x      1.36x      4.06 ns
            7-in-16-bit character   6.18x  3.98x        1.21x      1.00x      0.58 ns
            7-in-32-bit character   2.14x  1.45x        1.09x      1.00x      2.11 ns
            11-in-32-bit character  3.85x  2.93x        1.00x      1.49x      1.59 ns
            16-in-32-bit character  3.06x  2.48x        1.00x      1.20x      2.82 ns
            utf-8-sig character     3.36x  1.67x        1.00x      1.02x      0.57 ns
            utf-16le character      1.66x  1.00x        2.33x      2.31x      1.84 ns
            utf-16be character      1.50x  1.00x        2.51x      2.05x      2.27 ns
            utf-32le character      1.24x  1.00x        2.17x      1.94x      4.34 ns
            utf-32be character      1.33x  1.00x        2.33x      2.05x      4.33 ns
            double quote escape     4.96x  4.79x        1.00x      2.94x      1.25 ns
            backslash escape        5.00x  4.83x        1.00x      2.93x      1.24 ns
            character escape        5.64x  5.02x        1.00x      2.94x      1.25 ns
            7-bit escape            2.72x  3.38x        1.00x      1.74x      4.05 ns
            8-bit escape            2.36x  2.84x        1.00x      2.09x      4.88 ns
            11-bit escape           2.39x  2.90x        1.00x      2.02x      4.84 ns
            16-bit escape           1.92x  2.37x        1.00x      1.53x      6.01 ns
            21-bit escape           2.43x  2.56x        1.00x      1.53x      9.73 ns
            null                    2.25x  2.79x        1.00x      1.33x      9.29 ns
            boolean                 2.31x  3.00x        1.00x      1.16x      9.33 ns
            empty string            2.23x  2.63x        1.00x      1.21x     13.54 ns
            zero float              2.25x  1.72x        1.00x      1.01x     44.12 ns
            fixed-point float       2.32x  1.73x        1.00x      1.02x     43.28 ns
            scientific float        2.74x  2.01x        1.06x      1.00x     39.97 ns
            minimum float           9.14x  1.97x        1.00x      1.09x     44.84 ns
            <minimum float         13.68x  1.94x        1.00x      1.10x     44.13 ns
            maximum float           8.60x  2.49x        1.00x      1.06x     51.67 ns
            >maximum float          5.17x  1.00x [#d2]_ 5.25x [#d3]_ DNF    130.36 ns
            zero integer            4.71x  2.40x        1.06x      1.00x     13.98 ns
            32-bit (+) integer      2.43x  1.74x        1.01x      1.00x     43.64 ns
            32-bit (-) integer      2.48x  1.71x        1.02x      1.00x     43.22 ns
            64-bit (+) integer      2.45x  1.58x        1.00x      1.12x     61.70 ns
            64-bit (-) integer      1.41x  1.19x        1.00x      1.39x    109.94 ns
            >64-bit (+) integer     1.41x  1.18x        1.00x      1.74x    110.10 ns
            >64-bit (-) integer     1.40x  1.19x        1.00x      1.36x    112.19 ns
            empty list              1.15x  1.30x        1.00x      1.02x     64.13 ns
            non-empty list          1.40x  1.64x        1.09x      1.00x     81.93 ns
            empty dictionary        1.19x  1.30x        1.00x      1.04x     64.13 ns
            non-empty dictionary    1.25x  1.32x        1.02x      1.00x    152.96 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            40.17x 10.85x        1.00x      1.41x      0.10 ns
            inner space             7.22x  9.70x        1.00x      1.32x      0.10 ns
            7-bit character         5.02x  3.73x        1.52x      1.00x      0.36 ns
            8-bit character         2.29x  1.97x        1.00x      1.40x      1.54 ns
            11-bit character        2.73x  2.13x        1.00x      1.09x      1.58 ns
            16-bit character        2.88x  2.37x        1.16x      1.00x      1.87 ns
            21-bit character        2.23x  1.74x        1.14x      1.00x      3.42 ns
            copy 7-bit character    3.29x  2.43x        1.00x      1.71x      0.56 ns
            copy 8-bit character    2.16x  1.86x        1.00x      1.83x      1.65 ns
            copy 11-bit character   2.67x  2.07x        1.00x      1.66x      1.59 ns
            copy 16-bit character   2.45x  2.02x        1.00x      1.38x      2.22 ns
            copy 21-bit character   1.97x  1.58x        1.00x      1.31x      3.91 ns
            7-in-16-bit character   4.92x  3.39x        1.05x      1.00x      0.66 ns
            7-in-32-bit character   3.77x  2.24x        1.87x      1.00x      1.08 ns
            11-in-32-bit character  3.86x  2.86x        1.00x      2.05x      1.61 ns
            16-in-32-bit character  3.19x  2.46x        1.00x      1.43x      2.37 ns
            utf-8-sig character     3.37x  2.52x        1.00x      1.02x      0.57 ns
            utf-16le character      1.53x  1.00x        2.07x      1.98x      1.89 ns
            utf-16be character      1.46x  1.00x        2.10x      1.87x      2.11 ns
            utf-32le character      1.37x  1.00x        2.42x      2.15x      4.46 ns
            utf-32be character      1.36x  1.00x        2.27x      2.05x      4.84 ns
            double quote escape     3.97x  3.84x        1.00x      2.22x      1.65 ns
            backslash escape        3.85x  3.99x        1.00x      2.50x      1.66 ns
            character escape        3.71x  3.89x        1.00x      2.21x      1.66 ns
            7-bit escape            4.02x  4.04x        1.00x      1.65x      3.80 ns
            8-bit escape            3.15x  2.86x        1.00x      1.91x      4.79 ns
            11-bit escape           3.41x  3.15x        1.00x      2.11x      4.70 ns
            16-bit escape           3.46x  3.18x        1.00x      1.82x      5.44 ns
            21-bit escape           3.35x  3.14x        1.00x      1.72x      9.21 ns
            null                    2.38x  2.67x        1.00x      1.31x      9.87 ns
            boolean                 2.44x  3.02x        1.00x      1.44x      9.65 ns
            empty string            2.38x  2.63x        1.00x      1.28x     13.99 ns
            zero float              2.45x  1.86x        1.02x      1.00x     39.73 ns
            fixed-point float       2.62x  1.89x        1.00x      1.02x     39.67 ns
            scientific float        2.63x  1.95x        1.00x      1.05x     39.22 ns
            minimum float          10.59x  1.86x        1.00x      1.01x     42.22 ns
            <minimum float         17.07x  1.98x        1.03x      1.00x     40.23 ns
            maximum float           9.13x  2.65x        1.00x      1.03x     52.13 ns
            >maximum float          5.42x  1.00x [#e2]_ 5.39x [#e3]_ DNF    145.28 ns
            zero integer            5.12x  2.44x        1.34x      1.00x     14.54 ns
            32-bit (+) integer      2.74x  1.81x        1.00x      1.00x     39.13 ns
            32-bit (-) integer      2.77x  1.89x        1.03x      1.00x     38.22 ns
            64-bit (+) integer      2.78x  1.57x        1.00x      1.22x     56.59 ns
            64-bit (-) integer      1.37x  1.23x        1.00x      1.34x    116.34 ns
            >64-bit (+) integer     1.28x  1.20x        1.00x      1.65x    119.65 ns
            >64-bit (-) integer     1.28x  1.22x        1.00x      1.29x    119.91 ns
            empty list              1.28x  1.37x        1.00x      1.03x     55.68 ns
            non-empty list          1.39x  1.55x        1.07x      1.00x     73.41 ns
            empty dictionary        1.25x  1.40x        1.00x      1.03x     56.24 ns
            non-empty dictionary    1.19x  1.20x        1.00x      1.01x    149.80 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            44.09x 14.45x        1.00x      1.31x      0.10 ns
            inner space            14.63x 14.67x        1.00x      1.31x      0.10 ns
            7-bit character         4.55x  3.86x        1.87x      1.00x      0.35 ns
            8-bit character         2.08x  1.94x        1.00x      1.49x      1.58 ns
            11-bit character        2.56x  2.10x        1.00x      1.15x      1.57 ns
            16-bit character        2.96x  2.57x        1.20x      1.00x      1.83 ns
            21-bit character        1.85x  1.55x        1.00x      1.00x      3.86 ns
            copy 7-bit character    2.83x  2.41x        1.00x      2.03x      0.57 ns
            copy 8-bit character    1.95x  1.81x        1.00x      1.83x      1.69 ns
            copy 11-bit character   2.38x  1.95x        1.00x      1.93x      1.69 ns
            copy 16-bit character   2.54x  2.20x        1.00x      1.54x      2.15 ns
            copy 21-bit character   1.85x  1.55x        1.00x      1.75x      3.88 ns
            7-in-16-bit character   5.01x  3.80x        1.18x      1.00x      0.59 ns
            7-in-32-bit character   1.69x  1.21x        1.07x      1.00x      2.14 ns
            11-in-32-bit character  3.41x  2.69x        1.00x      1.62x      1.61 ns
            16-in-32-bit character  3.40x  2.89x        1.00x      1.49x      2.25 ns
            utf-8-sig character     3.09x  2.52x        1.00x      1.00x      0.57 ns
            utf-16le character      1.36x  1.00x        2.06x      2.01x      1.85 ns
            utf-16be character      1.35x  1.00x        1.97x      1.92x      2.07 ns
            utf-32le character      1.28x  1.00x        2.49x      2.18x      4.33 ns
            utf-32be character      1.27x  1.00x        2.47x      2.18x      4.40 ns
            double quote escape     4.97x  3.89x        1.00x      1.82x      1.58 ns
            backslash escape        5.03x  3.87x        1.00x      1.80x      1.59 ns
            character escape        5.08x  3.90x        1.00x      1.96x      1.58 ns
            7-bit escape            4.17x  3.82x        1.00x      1.72x      3.61 ns
            8-bit escape            3.25x  3.01x        1.00x      1.80x      4.59 ns
            11-bit escape           2.91x  2.71x        1.00x      1.44x      5.35 ns
            16-bit escape           2.93x  2.76x        1.00x      1.62x      5.22 ns
            21-bit escape           2.54x  2.37x        1.00x      1.40x     10.52 ns
            null                    2.10x  2.45x        1.00x      1.30x      9.44 ns
            boolean                 2.22x  2.65x        1.00x      1.00x      9.38 ns
            empty string            2.36x  2.68x        1.00x      1.21x     13.27 ns
            zero float              2.32x  1.76x        1.04x      1.00x     37.51 ns
            fixed-point float       2.32x  1.66x        1.00x      1.01x     38.32 ns
            scientific float        2.44x  1.83x        1.00x      1.02x     39.06 ns
            minimum float           9.46x  1.83x        1.00x      1.03x     41.12 ns
            <minimum float         13.88x  1.94x        1.00x      1.04x     40.35 ns
            maximum float           8.33x  2.00x        1.00x      1.02x     48.79 ns
            >maximum float          6.36x  1.00x [#f2]_ 6.39x [#f3]_ DNF     99.95 ns
            zero integer            4.47x  2.24x        1.13x      1.00x     14.19 ns
            32-bit (+) integer      2.29x  1.50x        1.02x      1.00x     43.91 ns
            32-bit (-) integer      2.82x  1.63x        1.08x      1.00x     41.49 ns
            64-bit (+) integer      2.53x  1.37x        1.00x      1.08x     61.74 ns
            64-bit (-) integer      1.35x  1.20x        1.00x      1.36x    114.30 ns
            >64-bit (+) integer     1.34x  1.18x        1.00x      1.68x    117.61 ns
            >64-bit (-) integer     1.37x  1.20x        1.00x      1.28x    117.84 ns
            empty list              1.22x  1.34x        1.03x      1.00x     55.15 ns
            non-empty list          1.36x  1.53x        1.04x      1.00x     74.37 ns
            empty dictionary        1.21x  1.39x        1.00x      1.02x     54.51 ns
            non-empty dictionary    1.12x  1.18x        1.00x      1.00x    160.44 ns
            ====================== ====== ====== ============ ========== ============

.. warning:: The Python version of :mod:`jsonyx` is up to 58.63x slower for
    encoding, 175.75x for incremental encoding and 81.15x for decoding, so make
    sure you have a
    `C compiler <https://wiki.python.org/moin/WindowsCompilers>`_ installed on
    Windows.
.. seealso:: :pypi:`floatium` and :pypi:`frepr` for enabling faster
    :class:`float` encoding.

.. rubric:: Footnotes

.. tab:: Python 3.15.2

    .. [#a1] integer exceeds 64-bit range
    .. [#a2] see :issue:`simdjson/fastpysimdjson#34`
    .. [#a3] overflow

.. only:: not latex

    .. tab:: Python 3.14.8

        .. [#b1] integer exceeds 64-bit range
        .. [#b2] see :issue:`simdjson/fastpysimdjson#34`
        .. [#b3] overflow

    .. tab:: Python 3.13.16

        .. [#c1] integer exceeds 64-bit range
        .. [#c2] see :issue:`simdjson/fastpysimdjson#34`
        .. [#c3] overflow

    .. tab:: Python 3.12.15

        .. [#d1] integer exceeds 64-bit range
        .. [#d2] see :issue:`simdjson/fastpysimdjson#34`
        .. [#d3] overflow

    .. tab:: Python 3.11.17

        .. [#e1] integer exceeds 64-bit range
        .. [#e2] see :issue:`simdjson/fastpysimdjson#34`
        .. [#e3] overflow

    .. tab:: Python 3.10.22

        .. [#f1] integer exceeds 64-bit range
        .. [#f2] see :issue:`simdjson/fastpysimdjson#34`
        .. [#f3] overflow