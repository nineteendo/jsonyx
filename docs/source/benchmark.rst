Benchmark (Dec 5, 2026)
=======================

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

        ====================== ======= ======= ============ ===== ============
        case                      json  jsonyx fastsimdjson rjson fastest time
        ====================== ======= ======= ============ ===== ============
        7-bit character         21.76x   6.11x        2.82x 1.00x      0.18 ns
        8-bit character          7.70x   3.12x        1.00x 2.57x      0.54 ns
        11-bit character         4.12x   2.16x        1.07x 1.00x      1.38 ns
        16-bit character         3.20x   1.68x        1.00x 1.29x      1.98 ns
        21-bit character         2.47x   1.32x        1.47x 1.00x      3.08 ns
        7-in-16-bit character   16.09x   6.13x        2.93x 1.00x      0.44 ns
        7-in-32-bit character   13.84x   5.77x        1.50x 1.00x      0.47 ns
        11-in-32-bit character   4.62x   2.08x        1.06x 1.00x      1.41 ns
        16-in-32-bit character   3.71x   1.90x        1.00x 1.64x      1.96 ns
        double quote escape      1.83x   1.75x        1.18x 1.00x      1.76 ns
        backslash escape         1.65x   1.59x        1.17x 1.00x      1.76 ns
        character escape         1.92x   1.86x        1.18x 1.00x      1.76 ns
        7-bit escape             2.81x   3.15x        1.00x 1.11x      1.88 ns
        null                     5.43x   5.19x        1.17x 1.00x      4.77 ns
        boolean                  5.17x   5.35x        1.31x 1.00x      4.89 ns
        empty string             4.94x   4.98x        1.24x 1.00x      5.43 ns
        fixed-point float       22.81x  16.27x        2.16x 1.00x      4.28 ns
        scientific float        14.76x  13.10x        1.57x 1.00x     20.82 ns
        minimum float           22.66x  21.01x        1.15x 1.00x     24.06 ns
        maximum float          108.25x 105.39x        1.66x 1.00x     18.13 ns
        32-bit (+) integer      12.51x  12.70x        1.76x 1.00x      3.63 ns
        32-bit (-) integer      12.50x  12.67x        1.78x 1.00x      3.70 ns
        64-bit (+) integer       7.10x   7.22x        1.87x 1.00x      9.76 ns
        64-bit (-) integer       7.12x   7.20x        1.89x 1.00x      9.90 ns
        >64-bit (+) integer      1.11x   1.00x   [#a1]_ DNF 2.83x     92.44 ns
        >64-bit (-) integer      1.03x   1.00x   [#a1]_ DNF 1.25x     94.40 ns
        empty list               4.56x   5.17x        1.04x 1.00x      6.83 ns
        non-empty list          11.72x   4.25x        1.04x 1.00x     12.14 ns
        empty dictionary         4.17x   5.52x        1.01x 1.00x      7.08 ns
        non-empty dictionary     7.94x   4.08x        1.09x 1.00x     21.47 ns
        ====================== ======= ======= ============ ===== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         21.58x   6.06x        2.63x 1.00x      0.18 ns
            8-bit character          7.56x   3.11x        1.00x 2.35x      0.54 ns
            11-bit character         3.38x   1.97x        1.00x 1.21x      1.53 ns
            16-bit character         3.86x   2.50x        1.00x 1.94x      1.61 ns
            21-bit character         2.55x   1.19x        1.18x 1.00x      3.01 ns
            7-in-16-bit character   10.59x   5.25x        2.61x 1.00x      0.50 ns
            7-in-32-bit character   15.80x   6.17x        1.59x 1.00x      0.43 ns
            11-in-32-bit character   5.06x   1.90x        1.27x 1.00x      1.31 ns
            16-in-32-bit character   3.80x   1.68x        1.00x 1.65x      1.96 ns
            double quote escape      2.34x   2.01x        1.36x 1.00x      1.53 ns
            backslash escape         2.22x   1.84x        1.36x 1.00x      1.52 ns
            character escape         2.37x   2.43x        1.35x 1.00x      1.54 ns
            7-bit escape             3.25x   3.23x        1.02x 1.00x      1.83 ns
            null                     4.89x   4.63x        1.02x 1.00x      5.05 ns
            boolean                  4.94x   4.64x        1.27x 1.00x      5.12 ns
            empty string            11.91x   5.58x        1.49x 1.00x      4.74 ns
            fixed-point float       23.48x  16.56x        2.74x 1.00x      4.01 ns
            scientific float        15.11x  13.46x        1.60x 1.00x     20.70 ns
            minimum float           25.12x  23.79x        1.09x 1.00x     24.08 ns
            maximum float          111.77x 109.82x        1.67x 1.00x     17.95 ns
            32-bit (+) integer      12.73x  12.40x        1.59x 1.00x      3.62 ns
            32-bit (-) integer      13.02x  12.34x        1.62x 1.00x      3.72 ns
            64-bit (+) integer       6.89x   6.62x        2.03x 1.00x     10.26 ns
            64-bit (-) integer       7.09x   7.56x        2.11x 1.00x     10.21 ns
            >64-bit (+) integer      1.06x   1.00x   [#b1]_ DNF 3.03x     89.97 ns
            >64-bit (-) integer      1.03x   1.00x   [#b1]_ DNF 1.34x     93.14 ns
            empty list               4.36x   5.00x        1.05x 1.00x      7.29 ns
            non-empty list          11.37x   4.11x        1.08x 1.00x     12.63 ns
            empty dictionary         4.44x   5.63x        1.12x 1.00x      6.58 ns
            non-empty dictionary    10.03x   3.83x        1.24x 1.00x     21.17 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         23.44x   6.33x        2.86x 1.00x      0.18 ns
            8-bit character          9.07x   4.15x        1.00x 3.57x      0.55 ns
            11-bit character         4.51x   2.57x        1.25x 1.00x      1.25 ns
            16-bit character         4.18x   2.87x        1.00x 1.37x      1.59 ns
            21-bit character         3.58x   2.20x        1.81x 1.00x      2.28 ns
            7-in-16-bit character   14.65x   9.49x        3.36x 1.00x      0.39 ns
            7-in-32-bit character   15.46x   7.69x        1.57x 1.00x      0.44 ns
            11-in-32-bit character   4.22x   1.99x        1.06x 1.00x      1.47 ns
            16-in-32-bit character   5.68x   2.08x        1.00x 1.42x      2.37 ns
            double quote escape      2.28x   2.39x        1.00x 1.16x      2.07 ns
            backslash escape         1.89x   1.72x        1.00x 1.14x      2.07 ns
            character escape         1.87x   1.87x        1.00x 1.14x      2.07 ns
            7-bit escape             3.24x   3.45x        1.00x 1.48x      1.79 ns
            null                     5.26x   5.46x        1.16x 1.00x      4.33 ns
            boolean                  6.09x   6.25x        1.66x 1.00x      4.03 ns
            empty string            11.34x   5.89x        1.43x 1.00x      4.73 ns
            fixed-point float       23.43x  17.83x        2.91x 1.00x      3.78 ns
            scientific float        14.68x  13.41x        1.66x 1.00x     20.66 ns
            minimum float           21.82x  20.76x        1.12x 1.00x     24.81 ns
            maximum float          123.64x 121.67x        1.73x 1.00x     17.57 ns
            32-bit (+) integer      18.54x  20.60x        1.77x 1.00x      3.63 ns
            32-bit (-) integer      18.38x  20.50x        1.67x 1.00x      3.72 ns
            64-bit (+) integer       8.41x   9.19x        2.01x 1.00x     10.41 ns
            64-bit (-) integer       8.22x   9.17x        2.05x 1.00x     10.40 ns
            >64-bit (+) integer      1.00x   1.07x   [#c1]_ DNF 2.24x    110.04 ns
            >64-bit (-) integer      1.13x   1.19x   [#c1]_ DNF 1.00x    100.65 ns
            empty list               4.73x   5.16x        1.15x 1.00x      7.08 ns
            non-empty list          10.76x   4.02x        1.14x 1.00x     13.22 ns
            empty dictionary         4.90x   5.90x        1.12x 1.00x      6.30 ns
            non-empty dictionary    12.39x   5.33x        1.45x 1.00x     16.28 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         13.06x   6.20x        2.86x 1.00x      0.18 ns
            8-bit character          5.56x   3.23x        1.00x 2.64x      0.56 ns
            11-bit character         3.60x   2.37x        1.00x 1.14x      1.61 ns
            16-bit character         3.57x   2.36x        1.00x 1.80x      1.60 ns
            21-bit character         3.21x   1.92x        1.51x 1.00x      2.34 ns
            7-in-16-bit character    9.26x   6.31x        2.58x 1.00x      0.50 ns
            7-in-32-bit character   13.37x   7.57x        1.56x 1.00x      0.45 ns
            11-in-32-bit character   5.14x   2.79x        1.23x 1.00x      1.31 ns
            16-in-32-bit character   3.58x   2.07x        1.00x 1.59x      2.03 ns
            double quote escape      1.20x   1.95x        1.00x 1.16x      2.07 ns
            backslash escape         1.41x   1.70x        1.00x 1.13x      2.09 ns
            character escape         1.51x   1.88x        1.00x 1.14x      2.08 ns
            7-bit escape             2.43x   3.45x        1.00x 1.47x      1.79 ns
            null                     5.17x   6.09x        1.16x 1.00x      3.90 ns
            boolean                  4.45x   5.05x        1.22x 1.00x      4.88 ns
            empty string            11.21x   5.96x        1.47x 1.00x      4.49 ns
            fixed-point float       24.74x  19.70x        2.99x 1.00x      3.55 ns
            scientific float        14.80x  13.70x        1.72x 1.00x     20.59 ns
            minimum float           22.60x  21.49x        1.11x 1.00x     23.87 ns
            maximum float          116.38x 115.50x        1.71x 1.00x     17.75 ns
            32-bit (+) integer      21.48x  25.11x        1.83x 1.00x      3.42 ns
            32-bit (-) integer      20.83x  24.59x        1.81x 1.00x      3.58 ns
            64-bit (+) integer       8.97x  10.30x        1.84x 1.00x     10.39 ns
            64-bit (-) integer       9.06x  10.34x        1.93x 1.00x     10.36 ns
            >64-bit (+) integer      1.00x   1.09x   [#d1]_ DNF 2.15x    119.45 ns
            >64-bit (-) integer      1.08x   1.25x   [#d1]_ DNF 1.00x    110.26 ns
            empty list               4.08x   4.78x        1.04x 1.00x      7.30 ns
            non-empty list          10.64x   4.23x        1.22x 1.00x     11.98 ns
            empty dictionary         4.35x   5.91x        1.13x 1.00x      6.21 ns
            non-empty dictionary    10.81x   4.90x        1.19x 1.00x     17.66 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         26.06x   6.20x        2.73x 1.00x      0.18 ns
            8-bit character          9.44x   3.55x        1.00x 2.98x      0.54 ns
            11-bit character         4.71x   2.56x        1.12x 1.00x      1.25 ns
            16-bit character         4.26x   2.54x        1.00x 1.24x      1.57 ns
            21-bit character         2.64x   1.54x        1.15x 1.00x      3.09 ns
            7-in-16-bit character   11.07x   4.87x        2.52x 1.00x      0.51 ns
            7-in-32-bit character   12.52x   5.74x        1.28x 1.00x      0.55 ns
            11-in-32-bit character   4.86x   2.56x        1.00x 1.09x      1.51 ns
            16-in-32-bit character   3.70x   2.04x        1.00x 1.49x      2.05 ns
            double quote escape      1.67x   1.50x        1.00x 1.19x      2.05 ns
            backslash escape         1.79x   1.39x        1.00x 1.16x      2.05 ns
            character escape         1.42x   1.80x        1.00x 1.15x      2.06 ns
            7-bit escape             3.36x   3.29x        1.00x 1.48x      1.80 ns
            null                    11.36x   5.38x        1.10x 1.00x      4.09 ns
            boolean                 11.23x   5.29x        1.27x 1.00x      4.38 ns
            empty string            17.57x   5.60x        1.62x 1.00x      4.63 ns
            fixed-point float       26.76x  14.76x        2.36x 1.00x      4.23 ns
            scientific float        14.53x  12.30x        1.64x 1.00x     20.54 ns
            minimum float           25.02x  23.04x        1.23x 1.00x     23.74 ns
            maximum float          112.38x 110.66x        1.70x 1.00x     17.68 ns
            32-bit (+) integer      29.69x  22.91x        3.19x 1.00x      3.40 ns
            32-bit (-) integer      29.28x  22.51x        3.13x 1.00x      3.48 ns
            64-bit (+) integer      10.92x   9.50x        1.82x 1.00x     10.55 ns
            64-bit (-) integer       9.78x   7.82x        1.58x 1.00x     12.35 ns
            >64-bit (+) integer      1.09x   1.00x   [#e1]_ DNF 1.32x    124.60 ns
            >64-bit (-) integer      1.32x   1.27x   [#e1]_ DNF 1.00x    101.76 ns
            empty list               7.33x   4.73x        1.02x 1.00x      7.29 ns
            non-empty list          15.41x   4.30x        1.00x 1.13x     11.24 ns
            empty dictionary         8.55x   5.51x        1.00x 1.15x      6.78 ns
            non-empty dictionary    22.04x   5.41x        1.67x 1.00x     16.75 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         23.91x   8.88x        2.83x 1.00x      0.18 ns
            8-bit character          9.73x   4.19x        1.00x 2.72x      0.54 ns
            11-bit character         3.13x   2.04x        1.00x 1.02x      1.57 ns
            16-bit character         3.70x   2.60x        1.00x 1.40x      1.55 ns
            21-bit character         2.57x   1.68x        1.26x 1.00x      2.81 ns
            7-in-16-bit character    8.40x   4.76x        2.39x 1.00x      0.53 ns
            7-in-32-bit character    9.27x   5.56x        1.15x 1.00x      0.61 ns
            11-in-32-bit character   3.91x   2.37x        1.00x 1.01x      1.63 ns
            16-in-32-bit character   3.25x   2.03x        1.00x 1.57x      2.05 ns
            double quote escape      1.86x   1.64x        1.00x 1.18x      2.02 ns
            backslash escape         2.36x   1.61x        1.00x 1.16x      2.02 ns
            character escape         1.99x   1.74x        1.00x 1.17x      2.02 ns
            7-bit escape             3.07x   3.42x        1.00x 1.46x      1.80 ns
            null                     9.61x   6.10x        1.10x 1.00x      4.34 ns
            boolean                  9.10x   5.70x        1.24x 1.00x      4.87 ns
            empty string            17.27x   7.23x        1.43x 1.00x      4.50 ns
            fixed-point float       30.13x  18.69x        2.56x 1.00x      3.56 ns
            scientific float        13.68x  11.95x        1.63x 1.00x     20.69 ns
            minimum float           22.45x  20.77x        1.16x 1.00x     23.80 ns
            maximum float          115.35x 113.86x        1.66x 1.00x     18.14 ns
            32-bit (+) integer      42.09x  35.00x        4.69x 1.00x      2.28 ns
            32-bit (-) integer      38.65x  33.18x        4.86x 1.00x      2.44 ns
            64-bit (+) integer      11.15x   9.97x        2.02x 1.00x     10.18 ns
            64-bit (-) integer      11.02x   9.85x        2.02x 1.00x     10.39 ns
            >64-bit (+) integer      1.13x   1.00x   [#f1]_ DNF 1.22x    127.20 ns
            >64-bit (-) integer      1.31x   1.26x   [#f1]_ DNF 1.00x     98.07 ns
            empty list               8.24x   6.01x        1.00x 1.11x      6.53 ns
            non-empty list          13.50x   5.07x        1.03x 1.00x     11.45 ns
            empty dictionary         8.12x   6.58x        1.00x 1.08x      6.32 ns
            non-empty dictionary    14.25x   4.69x        1.08x 1.00x     19.87 ns
            ====================== ======= ======= ============ ===== ============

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
        7-bit character         5.25x  1.05x        1.00x     2.99x      0.71 ns
        8-bit character         6.48x  1.00x        1.41x    13.07x      0.50 ns
        11-bit character        5.60x  1.60x        1.00x     9.05x      0.77 ns
        16-bit character        5.60x  1.62x        1.00x    12.71x      0.76 ns
        21-bit character        8.65x  1.00x        1.53x    25.23x      0.56 ns
        7-in-16-bit character   6.60x  1.90x        1.00x     3.73x      0.77 ns
        7-in-32-bit character   6.78x  1.00x        1.08x     3.91x      0.79 ns
        11-in-32-bit character  8.83x  1.00x        1.54x    13.29x      0.56 ns
        16-in-32-bit character  8.79x  1.00x        1.53x    18.75x      0.56 ns
        double quote escape     1.22x  1.00x        1.15x     2.77x      2.33 ns
        backslash escape        1.23x  1.00x        1.29x     3.08x      2.10 ns
        character escape        1.19x  1.00x        1.05x     2.51x      2.57 ns
        7-bit escape            1.12x  1.00x        1.04x     4.10x      3.82 ns
        null                   21.92x 10.24x        1.00x     1.73x      9.55 ns
        boolean                22.02x  9.25x        1.00x     1.78x     10.53 ns
        empty string           14.53x 12.23x        1.00x     1.48x     15.50 ns
        fixed-point float      32.37x 12.46x        1.00x     6.17x     15.32 ns
        scientific float       26.21x 14.94x        1.00x    11.25x     27.05 ns
        minimum float          29.24x 19.78x        1.00x    16.78x     32.36 ns
        maximum float          83.83x 73.37x        1.00x    70.75x     28.09 ns
        32-bit (+) integer     22.18x 10.74x        1.00x     4.67x     15.83 ns
        32-bit (-) integer     20.87x 10.27x        1.00x     4.41x     16.93 ns
        64-bit (+) integer     17.68x  9.02x        1.00x     5.42x     20.94 ns
        64-bit (-) integer     16.86x  8.58x        1.00x     5.51x     22.10 ns
        >64-bit (+) integer     3.55x  1.89x        1.00x     1.41x    111.05 ns
        >64-bit (-) integer     3.53x  1.86x        1.00x     1.40x    112.49 ns
        empty list             27.28x  7.21x        1.07x     1.00x     22.22 ns
        non-empty list         36.01x  6.86x        1.00x     1.16x     31.63 ns
        empty dictionary       34.94x  8.10x        1.00x     1.47x     20.42 ns
        non-empty dictionary   31.74x  8.23x        1.00x     1.31x     50.54 ns
        ====================== ====== ====== ============ ========= ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.24x  1.05x        1.00x     3.01x      0.71 ns
            8-bit character         6.44x  1.00x        1.41x    13.87x      0.50 ns
            11-bit character        5.02x  1.61x        1.00x     9.74x      0.77 ns
            16-bit character        4.94x  1.61x        1.00x    14.81x      0.77 ns
            21-bit character        9.81x  1.00x        1.53x    25.24x      0.56 ns
            7-in-16-bit character   6.05x  1.91x        1.00x     3.67x      0.77 ns
            7-in-32-bit character   7.29x  1.00x        1.08x     3.91x      0.79 ns
            11-in-32-bit character  9.87x  1.00x        1.53x    13.46x      0.56 ns
            16-in-32-bit character  9.82x  1.00x        1.53x    19.65x      0.56 ns
            double quote escape     1.38x  1.00x        1.20x     2.99x      2.33 ns
            backslash escape        1.44x  1.00x        1.29x     3.29x      2.12 ns
            character escape        1.21x  1.11x        1.00x     2.55x      2.72 ns
            7-bit escape            1.30x  1.00x        1.06x     4.21x      3.84 ns
            null                   18.50x  9.49x        1.00x     1.60x     10.27 ns
            boolean                19.36x  9.26x        1.00x     1.76x     10.63 ns
            empty string           12.43x 11.99x        1.00x     1.31x     16.07 ns
            fixed-point float      29.57x 11.38x        1.00x     5.53x     16.49 ns
            scientific float       25.86x 15.04x        1.00x    11.69x     27.14 ns
            minimum float          30.43x 21.68x        1.00x    18.79x     32.82 ns
            maximum float          84.57x 73.21x        1.00x    72.01x     28.58 ns
            32-bit (+) integer     21.31x 11.21x        1.00x     5.02x     15.86 ns
            32-bit (-) integer     20.20x 10.71x        1.00x     4.95x     16.69 ns
            64-bit (+) integer     15.39x  8.46x        1.00x     5.08x     23.49 ns
            64-bit (-) integer     15.24x  8.35x        1.00x     5.11x     23.65 ns
            >64-bit (+) integer     3.16x  1.76x        1.00x     1.31x    123.02 ns
            >64-bit (-) integer     3.12x  1.75x        1.00x     1.33x    123.35 ns
            empty list             25.98x  7.37x        1.05x     1.00x     22.07 ns
            non-empty list         33.70x  6.65x        1.00x     1.12x     32.63 ns
            empty dictionary       29.91x  7.46x        1.00x     1.37x     21.87 ns
            non-empty dictionary   28.49x  8.02x        1.00x     1.23x     52.27 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.68x  1.20x        1.00x     2.67x      0.70 ns
            8-bit character         6.97x  1.00x        1.41x    13.27x      0.50 ns
            11-bit character        5.59x  1.91x        1.00x     9.26x      0.77 ns
            16-bit character        5.41x  1.84x        1.00x    16.50x      0.79 ns
            21-bit character        5.88x  1.22x        1.00x    17.98x      0.96 ns
            7-in-16-bit character   5.93x  2.23x        1.00x     4.50x      0.76 ns
            7-in-32-bit character   6.48x  1.50x        1.00x     3.68x      0.86 ns
            11-in-32-bit character  5.94x  1.20x        1.00x     8.10x      0.85 ns
            16-in-32-bit character  5.81x  1.20x        1.00x    16.17x      0.85 ns
            double quote escape     1.23x  1.19x        1.00x     2.34x      2.76 ns
            backslash escape        1.32x  1.05x        1.00x     2.43x      2.67 ns
            character escape        1.28x  1.15x        1.00x     2.36x      2.75 ns
            7-bit escape            1.19x  1.01x        1.00x     4.18x      4.00 ns
            null                   16.68x  9.74x        1.00x     2.00x      9.01 ns
            boolean                17.99x  9.47x        1.00x     2.15x      9.29 ns
            empty string           11.06x 12.05x        1.00x     1.69x     14.38 ns
            fixed-point float      29.38x 11.17x        1.00x     6.26x     14.69 ns
            scientific float       23.94x 14.43x        1.00x    11.41x     26.96 ns
            minimum float          27.46x 19.50x        1.00x    17.29x     32.07 ns
            maximum float          89.04x 79.77x        1.00x    78.69x     27.96 ns
            32-bit (+) integer     17.85x  9.65x        1.00x     4.40x     15.23 ns
            32-bit (-) integer     17.31x  9.29x        1.00x     4.46x     15.76 ns
            64-bit (+) integer     13.53x  7.58x        1.00x     4.74x     21.47 ns
            64-bit (-) integer     13.39x  7.49x        1.00x     4.85x     21.71 ns
            >64-bit (+) integer     3.21x  1.88x        1.00x     1.46x     97.01 ns
            >64-bit (-) integer     3.22x  1.84x        1.00x     1.48x     97.44 ns
            empty list             19.86x  6.47x        1.00x     1.05x     22.77 ns
            non-empty list         27.41x  6.13x        1.00x     1.31x     31.60 ns
            empty dictionary       24.89x  6.95x        1.00x     1.40x     21.58 ns
            non-empty dictionary   24.06x  7.48x        1.00x     1.35x     51.86 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         3.13x  1.15x        1.00x     2.54x      0.71 ns
            8-bit character         4.09x  1.00x        1.42x    14.21x      0.50 ns
            11-bit character        4.97x  1.91x        1.00x     9.54x      0.77 ns
            16-bit character        4.95x  1.91x        1.00x    16.24x      0.77 ns
            21-bit character        5.36x  1.14x        1.00x    23.16x      0.89 ns
            7-in-16-bit character   4.84x  2.25x        1.00x     3.68x      0.82 ns
            7-in-32-bit character   5.42x  1.48x        1.00x     3.27x      0.93 ns
            11-in-32-bit character  5.69x  1.20x        1.00x     8.42x      0.86 ns
            16-in-32-bit character  5.63x  1.20x        1.00x    15.43x      0.85 ns
            double quote escape     1.00x  1.51x        1.34x     3.06x      2.30 ns
            backslash escape        1.04x  1.20x        1.00x     2.34x      2.69 ns
            character escape        1.04x  1.17x        1.00x     2.31x      2.70 ns
            7-bit escape            1.00x  1.21x        1.19x     4.81x      3.35 ns
            null                   18.62x 10.68x        1.00x     2.05x      8.78 ns
            boolean                20.50x 11.27x        1.00x     2.35x      8.33 ns
            empty string           12.35x 13.43x        1.00x     1.62x     13.79 ns
            fixed-point float      27.20x 10.95x        1.00x     6.09x     15.66 ns
            scientific float       24.09x 15.17x        1.00x    11.64x     27.00 ns
            minimum float          36.42x 19.58x        1.00x    16.53x     37.46 ns
            maximum float          88.53x 79.89x        1.00x    71.60x     30.29 ns
            32-bit (+) integer     20.46x 11.57x        1.00x     5.66x     14.06 ns
            32-bit (-) integer     18.11x 10.20x        1.00x     5.17x     15.98 ns
            64-bit (+) integer     15.04x  8.78x        1.00x     5.69x     20.23 ns
            64-bit (-) integer     14.94x  8.74x        1.00x     5.80x     20.36 ns
            >64-bit (+) integer     3.01x  1.83x        1.00x     1.43x    107.61 ns
            >64-bit (-) integer     3.01x  1.82x        1.00x     1.47x    107.76 ns
            empty list             21.75x  6.85x        1.00x     1.01x     21.83 ns
            non-empty list         30.63x  6.81x        1.00x     1.31x     29.73 ns
            empty dictionary       27.14x  7.66x        1.00x     1.40x     20.00 ns
            non-empty dictionary   26.51x  7.89x        1.00x     1.32x     50.40 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         6.44x  1.07x        1.00x     2.62x      0.69 ns
            8-bit character         7.94x  1.00x        1.39x    13.18x      0.50 ns
            11-bit character        5.58x  1.60x        1.00x     9.18x      0.77 ns
            16-bit character        5.58x  1.60x        1.00x    15.85x      0.77 ns
            21-bit character        5.39x  1.07x        1.00x    17.33x      0.96 ns
            7-in-16-bit character   6.22x  1.66x        1.00x     4.01x      0.77 ns
            7-in-32-bit character   5.99x  1.33x        1.00x     2.93x      0.96 ns
            11-in-32-bit character  5.50x  1.07x        1.00x     7.93x      0.96 ns
            16-in-32-bit character  5.39x  1.06x        1.00x    12.90x      0.96 ns
            double quote escape     1.30x  1.00x        1.16x     2.89x      2.34 ns
            backslash escape        1.57x  1.00x        1.27x     3.21x      2.11 ns
            character escape        1.00x  1.16x        1.02x     2.59x      2.61 ns
            7-bit escape            1.34x  1.00x        1.06x     4.28x      3.82 ns
            null                   20.77x  9.32x        1.00x     1.77x      9.23 ns
            boolean                20.82x  8.41x        1.00x     1.83x     10.23 ns
            empty string           14.27x 11.60x        1.00x     1.46x     14.57 ns
            fixed-point float      28.65x 10.00x        1.00x     5.32x     15.45 ns
            scientific float       24.33x 13.69x        1.00x    10.64x     26.30 ns
            minimum float          29.67x 20.67x        1.00x    18.12x     31.68 ns
            maximum float          83.60x 71.39x        1.00x    69.64x     28.83 ns
            32-bit (+) integer     19.93x  9.07x        1.00x     4.07x     16.26 ns
            32-bit (-) integer     18.67x  8.49x        1.00x     4.55x     17.32 ns
            64-bit (+) integer     15.36x  7.13x        1.00x     4.45x     22.53 ns
            64-bit (-) integer     14.92x  7.07x        1.00x     4.47x     22.77 ns
            >64-bit (+) integer     3.68x  1.80x        1.00x     1.38x    100.15 ns
            >64-bit (-) integer     3.66x  1.80x        1.00x     1.41x    100.31 ns
            empty list             25.08x  6.41x        1.03x     1.00x     22.61 ns
            non-empty list         30.39x  5.36x        1.00x     1.11x     35.47 ns
            empty dictionary       34.83x  6.89x        1.00x     1.32x     24.98 ns
            non-empty dictionary   30.92x  6.79x        1.00x     1.24x     55.89 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.92x  1.77x        1.00x     2.62x      0.69 ns
            8-bit character         6.06x  1.41x        1.00x     9.75x      0.69 ns
            11-bit character        4.32x  1.60x        1.00x     9.27x      0.77 ns
            16-bit character        4.30x  1.59x        1.00x    16.33x      0.77 ns
            21-bit character        4.42x  1.07x        1.00x    17.42x      0.96 ns
            7-in-16-bit character   4.60x  1.65x        1.00x     3.33x      0.77 ns
            7-in-32-bit character   4.44x  1.33x        1.00x     3.28x      0.96 ns
            11-in-32-bit character  4.43x  1.06x        1.00x     7.94x      0.96 ns
            16-in-32-bit character  4.41x  1.07x        1.00x    13.16x      0.96 ns
            double quote escape     1.31x  1.00x        1.05x     2.63x      2.56 ns
            backslash escape        1.67x  1.00x        1.14x     2.61x      2.61 ns
            character escape        1.64x  1.17x        1.00x     2.47x      2.73 ns
            7-bit escape            1.15x  1.15x        1.00x     4.12x      3.98 ns
            null                   27.55x 10.60x        1.00x     1.74x      9.29 ns
            boolean                27.61x  9.79x        1.00x     1.83x     10.09 ns
            empty string           18.61x 13.74x        1.00x     1.56x     14.10 ns
            fixed-point float      39.52x 11.06x        1.00x     5.26x     15.46 ns
            scientific float       30.58x 13.60x        1.00x    10.19x     26.42 ns
            minimum float          33.21x 19.16x        1.00x    16.35x     31.71 ns
            maximum float          95.71x 79.40x        1.00x    76.96x     27.56 ns
            32-bit (+) integer     25.06x 10.24x        1.00x     4.15x     15.79 ns
            32-bit (-) integer     23.90x  9.60x        1.00x     4.07x     16.74 ns
            64-bit (+) integer     18.37x  7.85x        1.00x     4.53x     22.41 ns
            64-bit (-) integer     18.24x  7.83x        1.00x     4.62x     22.50 ns
            >64-bit (+) integer     4.30x  1.92x        1.00x     1.39x     99.53 ns
            >64-bit (-) integer     4.24x  1.89x        1.00x     1.38x    101.20 ns
            empty list             32.78x  7.05x        1.01x     1.00x     22.83 ns
            non-empty list         40.30x  6.64x        1.00x     1.12x     32.35 ns
            empty dictionary       37.40x  7.25x        1.00x     1.35x     22.19 ns
            non-empty dictionary   38.69x  8.20x        1.00x     1.27x     51.38 ns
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
        outer space            34.52x  9.39x        1.00x      1.19x      0.10 ns
        inner space             7.63x 10.16x        1.00x      1.29x      0.10 ns
        7-bit character         5.75x  2.80x        1.64x      1.00x      0.33 ns
        8-bit character         2.10x  1.53x        1.00x      1.10x      1.64 ns
        11-bit character        2.73x  2.11x        1.00x      1.05x      1.54 ns
        16-bit character        3.73x  3.06x        1.48x      1.00x      1.42 ns
        21-bit character        2.38x  2.08x        1.25x      1.00x      3.04 ns
        7-in-16-bit character   4.10x  2.88x        1.00x      1.30x      0.79 ns
        7-in-32-bit character   2.00x  1.50x        1.00x      1.09x      1.90 ns
        11-in-32-bit character  3.40x  2.82x        1.00x      1.24x      1.63 ns
        16-in-32-bit character  3.20x  2.77x        1.00x      1.18x      2.19 ns
        utf-8-sig character     3.44x  1.80x        1.00x      1.05x      0.55 ns
        utf-16le character      1.75x  1.00x        1.99x      1.86x      1.75 ns
        utf-16be character      1.51x  1.00x        1.93x      1.79x      1.90 ns
        utf-32le character      1.27x  1.00x        2.45x      2.04x      3.55 ns
        utf-32be character      1.23x  1.00x        2.27x      1.90x      4.07 ns
        double quote escape     6.03x  4.16x        1.00x      2.40x      1.21 ns
        backslash escape        6.05x  4.19x        1.00x      2.41x      1.19 ns
        character escape        6.20x  4.38x        1.00x      2.44x      1.20 ns
        7-bit escape            4.17x  3.80x        1.00x      1.60x      3.34 ns
        8-bit escape            3.43x  3.13x        1.00x      1.86x      4.04 ns
        11-bit escape           3.26x  2.96x        1.00x      1.65x      4.59 ns
        16-bit escape           3.20x  2.95x        1.00x      1.67x      4.70 ns
        21-bit escape           2.90x  2.75x        1.00x      1.62x      8.77 ns
        null                    2.90x  3.48x        1.00x      1.42x      7.58 ns
        boolean                 2.82x  3.70x        1.00x      1.33x      8.05 ns
        empty string            2.42x  2.84x        1.00x      1.33x     12.65 ns
        fixed-point float       2.38x  1.89x        1.03x      1.00x     43.02 ns
        scientific float        2.81x  2.29x        1.09x      1.00x     40.19 ns
        minimum float           8.97x  8.53x        1.00x      1.05x     46.19 ns
        <minimum float         11.70x 11.23x        1.00x      1.04x     50.08 ns
        maximum float           8.97x  7.73x        1.10x      1.00x     55.71 ns
        >maximum float          1.08x  1.00x [#a2]_ 1.01x [#a3]_ DNF    652.71 ns
        32-bit (+) integer      4.62x  2.51x        1.09x      1.00x     14.02 ns
        32-bit (-) integer      4.99x  2.78x        1.11x      1.00x     13.84 ns
        64-bit (+) integer      2.47x  1.53x        1.02x      1.00x     48.36 ns
        64-bit (-) integer      2.61x  1.59x        1.03x      1.00x     48.12 ns
        >64-bit (+) integer     1.46x  1.13x        1.00x      1.79x    112.78 ns
        >64-bit (-) integer     1.50x  1.17x        1.00x      1.43x    111.51 ns
        empty list              1.18x  1.36x        1.01x      1.00x     61.48 ns
        empty dictionary        1.17x  1.32x        1.01x      1.00x     65.27 ns
        ====================== ====== ====== ============ ========== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            34.27x 10.21x        1.00x      1.38x      0.10 ns
            inner space            12.60x 10.21x        1.00x      1.29x      0.10 ns
            7-bit character         5.58x  2.75x        1.59x      1.00x      0.34 ns
            8-bit character         2.10x  1.53x        1.00x      1.27x      1.64 ns
            11-bit character        3.25x  2.45x        1.00x      1.10x      1.52 ns
            16-bit character        3.93x  3.20x        1.29x      1.00x      1.66 ns
            21-bit character        2.40x  1.98x        1.11x      1.00x      3.39 ns
            7-in-16-bit character   5.18x  3.39x        1.00x      1.60x      0.67 ns
            7-in-32-bit character   2.23x  1.50x        1.00x      1.07x      1.92 ns
            11-in-32-bit character  4.24x  3.34x        1.00x      1.81x      1.53 ns
            16-in-32-bit character  3.75x  3.14x        1.00x      1.34x      2.25 ns
            utf-8-sig character     3.54x  1.75x        1.00x      1.03x      0.53 ns
            utf-16le character      1.70x  1.00x        1.99x      1.91x      1.73 ns
            utf-16be character      1.66x  1.00x        1.97x      1.85x      1.84 ns
            utf-32le character      1.32x  1.00x        2.08x      1.80x      4.47 ns
            utf-32be character      1.42x  1.00x        2.24x      1.94x      3.99 ns
            double quote escape     7.10x  4.87x        1.00x      2.60x      1.20 ns
            backslash escape        7.05x  4.89x        1.00x      2.52x      1.21 ns
            character escape        6.68x  4.87x        1.00x      2.51x      1.21 ns
            7-bit escape            4.90x  4.09x        1.00x      1.58x      3.34 ns
            8-bit escape            4.21x  3.55x        1.00x      2.03x      3.91 ns
            11-bit escape           3.69x  3.06x        1.00x      1.68x      4.56 ns
            16-bit escape           3.48x  2.94x        1.00x      1.62x      4.84 ns
            21-bit escape           3.37x  2.91x        1.00x      1.60x      8.75 ns
            null                    2.72x  3.25x        1.00x      1.36x      7.74 ns
            boolean                 2.60x  3.31x        1.00x      1.26x      8.24 ns
            empty string            2.69x  2.57x        1.00x      1.31x     13.71 ns
            fixed-point float       2.47x  1.92x        1.09x      1.00x     40.98 ns
            scientific float        2.58x  2.15x        1.03x      1.00x     42.63 ns
            minimum float          11.01x  9.84x        1.20x      1.00x     46.48 ns
            <minimum float         19.01x 17.93x        1.01x      1.00x     46.31 ns
            maximum float           9.10x  8.76x        1.00x      1.02x     54.29 ns
            >maximum float          1.01x  1.00x [#b2]_ 1.01x [#b3]_ DNF    748.22 ns
            32-bit (+) integer      4.29x  2.43x        1.03x      1.00x     14.85 ns
            32-bit (-) integer      4.41x  2.46x        1.00x      1.00x     15.27 ns
            64-bit (+) integer      2.32x  1.54x        1.00x      1.00x     47.15 ns
            64-bit (-) integer      2.41x  1.56x        1.00x      1.00x     47.27 ns
            >64-bit (+) integer     1.32x  1.14x        1.00x      1.73x    113.93 ns
            >64-bit (-) integer     1.34x  1.16x        1.00x      1.40x    113.08 ns
            empty list              1.20x  1.30x        1.01x      1.00x     63.70 ns
            empty dictionary        1.21x  1.32x        1.02x      1.00x     64.57 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            30.00x  9.37x        1.00x      1.20x      0.10 ns
            inner space             7.52x  9.97x        1.00x      1.29x      0.10 ns
            7-bit character         5.44x  4.04x        1.69x      1.00x      0.36 ns
            8-bit character         2.27x  1.95x        1.00x      1.41x      1.79 ns
            11-bit character        2.96x  2.48x        1.00x      1.28x      1.52 ns
            16-bit character        2.72x  2.46x        1.12x      1.00x      1.87 ns
            21-bit character        1.93x  1.67x        1.00x      1.03x      3.77 ns
            7-in-16-bit character   4.10x  3.36x        1.00x      1.68x      0.67 ns
            7-in-32-bit character   1.77x  1.25x        1.00x      1.04x      1.91 ns
            11-in-32-bit character  3.47x  2.85x        1.00x      1.51x      1.53 ns
            16-in-32-bit character  3.11x  2.67x        1.00x      1.52x      2.19 ns
            utf-8-sig character     3.47x  2.58x        1.00x      1.00x      0.54 ns
            utf-16le character      1.28x  1.00x        1.99x      2.03x      1.75 ns
            utf-16be character      1.22x  1.00x        1.91x      1.93x      1.96 ns
            utf-32le character      1.29x  1.00x        2.88x      2.65x      3.33 ns
            utf-32be character      1.32x  1.00x        2.97x      2.78x      3.08 ns
            double quote escape     6.25x  4.94x        1.00x      3.16x      1.20 ns
            backslash escape        6.15x  5.01x        1.00x      3.16x      1.20 ns
            character escape        5.33x  5.01x        1.00x      3.15x      1.21 ns
            7-bit escape            3.66x  3.46x        1.00x      1.65x      3.83 ns
            8-bit escape            2.91x  2.78x        1.00x      1.84x      4.83 ns
            11-bit escape           2.61x  2.45x        1.00x      1.52x      5.49 ns
            16-bit escape           2.45x  2.33x        1.00x      1.49x      5.85 ns
            21-bit escape           2.72x  2.53x        1.00x      1.61x      9.56 ns
            null                    2.42x  2.72x        1.00x      1.08x      9.43 ns
            boolean                 2.42x  2.80x        1.00x      1.19x      9.45 ns
            empty string            2.25x  2.36x        1.00x      1.09x     14.41 ns
            fixed-point float       2.25x  1.85x        1.00x      1.04x     42.41 ns
            scientific float        2.48x  2.19x        1.01x      1.00x     41.85 ns
            minimum float           9.27x  8.91x        1.00x      1.02x     44.28 ns
            <minimum float         13.58x 13.25x        1.00x      1.04x     44.35 ns
            maximum float           8.37x  8.19x        1.00x      1.02x     52.47 ns
            >maximum float          1.02x  1.00x [#c2]_ 1.02x [#c3]_ DNF    648.55 ns
            32-bit (+) integer      4.89x  2.32x        1.08x      1.00x     13.71 ns
            32-bit (-) integer      4.47x  2.37x        1.07x      1.00x     16.49 ns
            64-bit (+) integer      2.48x  1.68x        1.13x      1.00x     46.20 ns
            64-bit (-) integer      2.38x  1.58x        1.05x      1.00x     45.57 ns
            >64-bit (+) integer     1.33x  1.11x        1.00x      1.63x    113.66 ns
            >64-bit (-) integer     1.36x  1.15x        1.00x      1.31x    113.54 ns
            empty list              1.26x  1.36x        1.02x      1.00x     61.02 ns
            empty dictionary        1.22x  1.30x        1.00x      1.00x     63.95 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            29.65x  9.65x        1.00x      1.32x      0.10 ns
            inner space            11.94x  9.49x        1.00x      1.29x      0.10 ns
            7-bit character         5.21x  3.84x        1.53x      1.00x      0.35 ns
            8-bit character         2.39x  2.10x        1.00x      1.43x      1.65 ns
            11-bit character        2.80x  2.01x        1.00x      1.28x      1.53 ns
            16-bit character        3.38x  2.72x        1.19x      1.00x      1.86 ns
            21-bit character        2.02x  1.53x        1.00x      1.02x      3.79 ns
            7-in-16-bit character   5.11x  3.34x        1.00x      1.67x      0.68 ns
            7-in-32-bit character   2.21x  1.24x        1.00x      1.04x      1.92 ns
            11-in-32-bit character  3.85x  2.60x        1.00x      1.50x      1.55 ns
            16-in-32-bit character  3.53x  2.73x        1.00x      1.43x      2.34 ns
            utf-8-sig character     3.51x  2.60x        1.00x      1.02x      0.54 ns
            utf-16le character      1.68x  1.00x        2.36x      2.35x      1.78 ns
            utf-16be character      1.57x  1.00x        2.13x      2.14x      2.12 ns
            utf-32le character      1.58x  1.00x        2.72x      2.50x      3.32 ns
            utf-32be character      1.50x  1.00x        2.51x      2.34x      3.77 ns
            double quote escape     5.13x  4.66x        1.00x      2.90x      1.22 ns
            backslash escape        5.19x  4.84x        1.00x      2.95x      1.20 ns
            character escape        5.67x  4.77x        1.00x      2.94x      1.21 ns
            7-bit escape            2.86x  3.35x        1.00x      1.64x      3.82 ns
            8-bit escape            2.25x  2.64x        1.00x      1.83x      4.86 ns
            11-bit escape           2.08x  2.42x        1.00x      1.54x      5.50 ns
            16-bit escape           1.93x  2.22x        1.00x      1.43x      5.98 ns
            21-bit escape           2.38x  2.44x        1.00x      1.51x      9.57 ns
            null                    2.22x  2.71x        1.00x      1.26x      9.21 ns
            boolean                 2.12x  2.81x        1.00x      1.24x      9.16 ns
            empty string            2.24x  2.54x        1.00x      1.19x     13.39 ns
            fixed-point float       2.42x  1.97x        1.05x      1.00x     40.56 ns
            scientific float        2.79x  2.29x        1.08x      1.00x     39.60 ns
            minimum float           9.21x  8.84x        1.00x      1.07x     44.55 ns
            <minimum float         13.46x 13.18x        1.00x      1.08x     44.13 ns
            maximum float           8.62x  8.49x        1.00x      1.05x     51.11 ns
            >maximum float          1.01x  1.00x [#d2]_ 1.02x [#d3]_ DNF    661.12 ns
            32-bit (+) integer      4.68x  2.29x        1.01x      1.00x     14.66 ns
            32-bit (-) integer      5.48x  2.84x        1.16x      1.00x     12.72 ns
            64-bit (+) integer      2.33x  1.53x        1.02x      1.00x     47.15 ns
            64-bit (-) integer      2.45x  1.62x        1.03x      1.00x     46.78 ns
            >64-bit (+) integer     1.39x  1.09x        1.00x      1.76x    111.95 ns
            >64-bit (-) integer     1.36x  1.15x        1.00x      1.39x    111.79 ns
            empty list              1.26x  1.36x        1.02x      1.00x     61.65 ns
            empty dictionary        1.20x  1.31x        1.00x      1.03x     63.75 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            40.14x  9.84x        1.00x      1.30x      0.10 ns
            inner space             7.14x  9.67x        1.00x      1.31x      0.10 ns
            7-bit character         5.21x  3.83x        1.54x      1.00x      0.35 ns
            8-bit character         2.09x  1.80x        1.00x      1.28x      1.66 ns
            11-bit character        2.73x  2.11x        1.00x      1.12x      1.54 ns
            16-bit character        2.89x  2.37x        1.16x      1.00x      1.84 ns
            21-bit character        2.18x  1.70x        1.11x      1.00x      3.43 ns
            7-in-16-bit character   4.64x  3.23x        1.00x      1.62x      0.68 ns
            7-in-32-bit character   2.07x  1.21x        1.00x      1.13x      1.92 ns
            11-in-32-bit character  3.49x  2.54x        1.00x      1.96x      1.66 ns
            16-in-32-bit character  3.29x  2.54x        1.00x      1.51x      2.21 ns
            utf-8-sig character     3.51x  2.61x        1.00x      1.04x      0.54 ns
            utf-16le character      1.52x  1.00x        2.08x      1.99x      1.83 ns
            utf-16be character      1.47x  1.00x        1.98x      1.89x      2.06 ns
            utf-32le character      1.38x  1.00x        2.35x      2.10x      4.37 ns
            utf-32be character      1.37x  1.00x        2.32x      2.08x      4.47 ns
            double quote escape     3.91x  3.78x        1.00x      2.16x      1.57 ns
            backslash escape        3.85x  3.80x        1.00x      2.15x      1.57 ns
            character escape        3.74x  3.78x        1.00x      2.16x      1.56 ns
            7-bit escape            3.94x  3.57x        1.00x      1.62x      3.59 ns
            8-bit escape            3.08x  2.80x        1.00x      1.85x      4.61 ns
            11-bit escape           2.98x  2.64x        1.00x      1.55x      5.27 ns
            16-bit escape           3.03x  2.69x        1.00x      1.71x      5.18 ns
            21-bit escape           2.62x  2.29x        1.00x      1.46x     10.31 ns
            null                    2.29x  2.84x        1.00x      1.09x      9.18 ns
            boolean                 2.37x  2.77x        1.00x      1.37x      9.31 ns
            empty string            2.46x  2.72x        1.00x      1.30x     13.16 ns
            fixed-point float       2.36x  1.95x        1.00x      1.03x     38.67 ns
            scientific float        2.65x  2.20x        1.00x      1.04x     37.64 ns
            minimum float          10.58x 10.13x        1.00x      1.01x     41.11 ns
            <minimum float         16.15x 15.68x        1.00x      1.02x     40.58 ns
            maximum float           9.63x  9.31x        1.00x      1.01x     48.33 ns
            >maximum float          1.02x  1.00x [#e2]_ 1.02x [#e3]_ DNF    716.57 ns
            32-bit (+) integer      4.77x  2.40x        1.28x      1.00x     13.99 ns
            32-bit (-) integer      4.67x  2.57x        1.26x      1.00x     14.22 ns
            64-bit (+) integer      2.52x  1.52x        1.00x      1.00x     44.38 ns
            64-bit (-) integer      2.64x  1.66x        1.05x      1.00x     42.50 ns
            >64-bit (+) integer     1.27x  1.11x        1.00x      1.61x    121.57 ns
            >64-bit (-) integer     1.30x  1.11x        1.00x      1.34x    120.33 ns
            empty list              1.28x  1.35x        1.00x      1.00x     55.63 ns
            empty dictionary        1.24x  1.37x        1.00x      1.05x     55.17 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            44.72x 14.57x        1.00x      1.32x      0.10 ns
            inner space            14.40x 14.47x        1.00x      1.30x      0.10 ns
            7-bit character         4.66x  3.96x        1.61x      1.00x      0.34 ns
            8-bit character         1.96x  1.82x        1.00x      1.41x      1.64 ns
            11-bit character        2.59x  2.11x        1.00x      1.18x      1.54 ns
            16-bit character        2.97x  2.59x        1.18x      1.00x      1.79 ns
            21-bit character        1.85x  1.54x        1.00x      1.11x      3.79 ns
            7-in-16-bit character   4.20x  3.16x        1.00x      1.57x      0.70 ns
            7-in-32-bit character   1.83x  1.21x        1.00x      1.04x      1.92 ns
            11-in-32-bit character  3.48x  2.70x        1.00x      1.67x      1.53 ns
            16-in-32-bit character  3.12x  2.59x        1.00x      1.54x      2.27 ns
            utf-8-sig character     3.02x  2.66x        1.10x      1.00x      0.56 ns
            utf-16le character      1.41x  1.00x        2.14x      2.10x      1.74 ns
            utf-16be character      1.36x  1.00x        2.01x      1.97x      2.02 ns
            utf-32le character      1.28x  1.00x        2.41x      2.22x      4.27 ns
            utf-32be character      1.27x  1.00x        2.39x      2.22x      4.29 ns
            double quote escape     5.06x  3.99x        1.00x      1.89x      1.55 ns
            backslash escape        4.98x  3.89x        1.00x      1.88x      1.57 ns
            character escape        4.96x  3.86x        1.00x      1.85x      1.57 ns
            7-bit escape            4.16x  3.72x        1.00x      1.45x      3.59 ns
            8-bit escape            3.21x  2.93x        1.00x      1.72x      4.67 ns
            11-bit escape           2.96x  2.73x        1.00x      1.44x      5.26 ns
            16-bit escape           2.99x  2.84x        1.00x      1.53x      5.16 ns
            21-bit escape           2.51x  2.36x        1.00x      1.40x     10.26 ns
            null                    2.11x  2.71x        1.00x      1.30x      9.20 ns
            boolean                 2.24x  2.72x        1.00x      1.16x      9.33 ns
            empty string            2.31x  2.86x        1.00x      1.16x     13.29 ns
            fixed-point float       2.25x  1.93x        1.00x      1.03x     38.16 ns
            scientific float        2.44x  2.08x        1.02x      1.00x     38.41 ns
            minimum float           9.41x  8.96x        1.01x      1.00x     40.63 ns
            <minimum float         13.98x 13.51x        1.00x      1.07x     40.29 ns
            maximum float           8.58x  7.60x        1.00x      1.00x     47.61 ns
            >maximum float          1.06x  1.00x [#f2]_ 1.07x [#f3]_ DNF    596.18 ns
            32-bit (+) integer      3.86x  2.10x        1.00x      1.02x     15.82 ns
            32-bit (-) integer      5.60x  2.70x        1.12x      1.00x     14.20 ns
            64-bit (+) integer      2.53x  1.57x        1.04x      1.00x     42.20 ns
            64-bit (-) integer      2.63x  1.62x        1.05x      1.00x     41.79 ns
            >64-bit (+) integer     1.34x  1.14x        1.00x      1.69x    118.00 ns
            >64-bit (-) integer     1.29x  1.15x        1.00x      1.33x    118.16 ns
            empty list              1.23x  1.41x        1.00x      1.01x     54.76 ns
            empty dictionary        1.24x  1.43x        1.00x      1.01x     53.38 ns
            ====================== ====== ====== ============ ========== ============

.. warning:: The Python version of :mod:`jsonyx` is up to 94.49x slower for
    encoding, 126.19x for streaming and 80.50x for decoding, so make sure you
    have a
    `C compiler <https://wiki.python.org/moin/WindowsCompilers>`_ installed on
    Windows.
.. seealso:: :pypi:`floatium` and :pypi:`frepr` for enabling faster
    :class:`float` encoding.

.. rubric:: Footnotes

.. tab:: Python 3.15.2

    .. [#a1] integer exceeds 64-bit range
    .. [#a2] overflow, reparsed with :mod:`json`
    .. [#a3] overflow

.. only:: not latex

    .. tab:: Python 3.14.8

        .. [#b1] integer exceeds 64-bit range
        .. [#b2] overflow, reparsed with :mod:`json`
        .. [#b3] overflow

    .. tab:: Python 3.13.16

        .. [#c1] integer exceeds 64-bit range
        .. [#c2] overflow, reparsed with :mod:`json`
        .. [#c3] overflow

    .. tab:: Python 3.12.15

        .. [#d1] integer exceeds 64-bit range
        .. [#d2] overflow, reparsed with :mod:`json`
        .. [#d3] overflow

    .. tab:: Python 3.11.17

        .. [#e1] integer exceeds 64-bit range
        .. [#e2] overflow, reparsed with :mod:`json`
        .. [#e3] overflow

    .. tab:: Python 3.10.22

        .. [#f1] integer exceeds 64-bit range
        .. [#f2] overflow, reparsed with :mod:`json`
        .. [#f3] overflow