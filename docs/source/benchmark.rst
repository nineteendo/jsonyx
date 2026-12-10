Benchmark (Dec 10, 2026)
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

        ====================== ======= ======= ============ ===== ============
        case                      json  jsonyx fastsimdjson rjson fastest time
        ====================== ======= ======= ============ ===== ============
        7-bit character         22.11x   8.91x        2.86x 1.00x      0.18 ns
        8-bit character          7.62x   3.96x        1.00x 2.25x      0.57 ns
        11-bit character         3.95x   1.85x        1.23x 1.00x      1.46 ns
        16-bit character         3.76x   1.76x        1.00x 1.68x      1.63 ns
        21-bit character         3.25x   1.91x        1.82x 1.00x      2.39 ns
        copy 7-bit character    21.23x  25.12x        2.91x 1.00x      0.19 ns
        copy 8-bit character     3.02x   3.19x        1.50x 1.00x      1.41 ns
        copy 11-bit character    4.06x   3.71x        2.07x 1.00x      1.41 ns
        copy 16-bit character    2.45x   2.24x        1.64x 1.00x      2.45 ns
        copy 21-bit character    3.18x   3.03x        3.06x 1.00x      2.42 ns
        7-in-16-bit character   12.84x   4.58x        2.93x 1.00x      0.45 ns
        7-in-32-bit character   13.73x   6.79x        1.49x 1.00x      0.47 ns
        11-in-32-bit character   4.61x   2.42x        1.07x 1.00x      1.42 ns
        16-in-32-bit character   3.66x   2.14x        1.00x 1.66x      2.00 ns
        double quote escape      1.83x   2.31x        1.18x 1.00x      1.78 ns
        backslash escape         1.56x   1.90x        1.11x 1.00x      1.89 ns
        character escape         1.95x   2.09x        1.23x 1.00x      1.83 ns
        7-bit escape             3.98x   3.88x        1.00x 1.18x      1.82 ns
        null                     5.08x   5.60x        1.07x 1.00x      5.00 ns
        boolean                  5.26x   5.77x        1.30x 1.00x      4.99 ns
        empty string             5.01x   5.75x        1.34x 1.00x      5.53 ns
        fixed-point float       22.81x  16.87x        2.27x 1.00x      4.33 ns
        scientific float        15.35x  13.28x        1.59x 1.00x     21.01 ns
        minimum float           23.55x  21.33x        1.16x 1.00x     24.20 ns
        maximum float          109.13x 107.40x        1.69x 1.00x     18.18 ns
        32-bit (+) integer      12.98x   8.59x        1.79x 1.00x      3.65 ns
        32-bit (-) integer      12.56x   8.43x        1.80x 1.00x      3.73 ns
        64-bit (+) integer       7.18x   4.70x        1.91x 1.00x      9.87 ns
        64-bit (-) integer       5.52x   3.64x        1.50x 1.00x     12.91 ns
        >64-bit (+) integer      1.00x   1.05x   [#a1]_ DNF 2.77x    100.60 ns
        >64-bit (-) integer      1.00x   1.00x   [#a1]_ DNF 1.20x    105.33 ns
        empty list               4.44x   4.99x        1.00x 1.03x      7.57 ns
        non-empty list          12.56x   4.56x        1.14x 1.00x     12.43 ns
        empty dictionary         4.15x   5.42x        1.00x 1.01x      7.04 ns
        non-empty dictionary     8.04x   4.14x        1.10x 1.00x     21.69 ns
        ====================== ======= ======= ============ ===== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         21.94x   8.88x        2.70x 1.00x      0.18 ns
            8-bit character          7.50x   3.84x        1.00x 2.49x      0.54 ns
            11-bit character         3.38x   2.09x        1.00x 1.21x      1.53 ns
            16-bit character         3.88x   2.66x        1.00x 1.97x      1.59 ns
            21-bit character         3.31x   1.74x        1.51x 1.00x      2.33 ns
            copy 7-bit character    22.11x  21.76x        2.71x 1.00x      0.17 ns
            copy 8-bit character     3.14x   3.08x        1.53x 1.00x      1.34 ns
            copy 11-bit character    2.78x   2.86x        1.54x 1.00x      1.86 ns
            copy 16-bit character    1.97x   2.02x        1.25x 1.00x      3.14 ns
            copy 21-bit character    3.27x   2.88x        2.78x 1.00x      2.35 ns
            7-in-16-bit character   10.61x   5.74x        2.58x 1.00x      0.50 ns
            7-in-32-bit character   15.64x   7.25x        1.58x 1.00x      0.44 ns
            11-in-32-bit character   5.10x   2.26x        1.28x 1.00x      1.30 ns
            16-in-32-bit character   3.77x   1.91x        1.00x 1.63x      1.97 ns
            double quote escape      2.34x   2.64x        1.36x 1.00x      1.53 ns
            backslash escape         2.21x   2.29x        1.36x 1.00x      1.52 ns
            character escape         2.38x   2.53x        1.35x 1.00x      1.53 ns
            7-bit escape             3.37x   3.46x        1.00x 1.03x      1.78 ns
            null                     4.45x   5.05x        1.02x 1.00x      5.04 ns
            boolean                  4.97x   5.16x        1.27x 1.00x      5.13 ns
            empty string            11.90x   6.33x        1.54x 1.00x      4.73 ns
            fixed-point float       23.22x  17.99x        2.69x 1.00x      4.01 ns
            scientific float        15.08x  13.65x        1.60x 1.00x     20.69 ns
            minimum float           25.14x  23.77x        1.15x 1.00x     24.12 ns
            maximum float          112.41x 110.72x        1.67x 1.00x     17.94 ns
            32-bit (+) integer      12.62x   7.87x        1.59x 1.00x      3.63 ns
            32-bit (-) integer      12.81x   7.88x        1.61x 1.00x      3.71 ns
            64-bit (+) integer       6.82x   4.25x        2.10x 1.00x     10.05 ns
            64-bit (-) integer       6.71x   4.56x        2.14x 1.00x     10.20 ns
            >64-bit (+) integer      1.00x   1.08x   [#b1]_ DNF 2.78x     98.45 ns
            >64-bit (-) integer      1.00x   1.03x   [#b1]_ DNF 1.23x     99.47 ns
            empty list               4.32x   5.01x        1.06x 1.00x      7.25 ns
            non-empty list          11.24x   4.43x        1.08x 1.00x     12.67 ns
            empty dictionary         4.36x   5.86x        1.15x 1.00x      6.59 ns
            non-empty dictionary    10.03x   4.11x        1.24x 1.00x     21.16 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         23.35x   6.19x        2.85x 1.00x      0.18 ns
            8-bit character          8.90x   4.05x        1.00x 3.47x      0.56 ns
            11-bit character         4.49x   2.37x        1.23x 1.00x      1.26 ns
            16-bit character         4.17x   2.50x        1.00x 1.36x      1.60 ns
            21-bit character         3.61x   2.21x        1.84x 1.00x      2.27 ns
            copy 7-bit character    23.35x  18.90x        2.85x 1.00x      0.18 ns
            copy 8-bit character     2.59x   2.52x        1.07x 1.00x      1.95 ns
            copy 11-bit character    4.44x   3.94x        2.40x 1.00x      1.27 ns
            copy 16-bit character    3.18x   2.82x        1.84x 1.00x      2.17 ns
            copy 21-bit character    3.52x   3.29x        3.13x 1.00x      2.35 ns
            7-in-16-bit character   14.56x   7.63x        3.37x 1.00x      0.39 ns
            7-in-32-bit character   15.51x   8.73x        1.58x 1.00x      0.44 ns
            11-in-32-bit character   5.17x   2.47x        1.23x 1.00x      1.20 ns
            16-in-32-bit character   3.75x   2.26x        1.00x 2.14x      2.16 ns
            double quote escape      1.95x   2.29x        1.00x 1.07x      2.34 ns
            backslash escape         1.94x   1.47x        1.09x 1.00x      2.36 ns
            character escape         1.87x   1.57x        1.00x 1.14x      2.07 ns
            7-bit escape             3.24x   3.33x        1.00x 1.48x      1.78 ns
            null                     5.37x   5.96x        1.22x 1.00x      4.33 ns
            boolean                  6.18x   6.12x        1.67x 1.00x      4.02 ns
            empty string            11.34x   5.62x        1.48x 1.00x      4.74 ns
            fixed-point float       23.60x  17.59x        2.88x 1.00x      3.79 ns
            scientific float        14.69x  13.44x        1.65x 1.00x     20.63 ns
            minimum float           21.95x  20.89x        1.12x 1.00x     24.75 ns
            maximum float          123.25x 122.16x        1.74x 1.00x     17.55 ns
            32-bit (+) integer      18.54x   7.50x        1.79x 1.00x      3.62 ns
            32-bit (-) integer      18.19x   7.50x        1.75x 1.00x      3.74 ns
            64-bit (+) integer       8.11x   4.15x        2.03x 1.00x     10.28 ns
            64-bit (-) integer       8.17x   4.24x        2.01x 1.00x     10.48 ns
            >64-bit (+) integer      1.00x   1.16x   [#c1]_ DNF 2.25x    109.56 ns
            >64-bit (-) integer      1.18x   1.25x   [#c1]_ DNF 1.00x    100.81 ns
            empty list               4.58x   5.37x        1.13x 1.00x      7.08 ns
            non-empty list          11.05x   4.06x        1.16x 1.00x     12.96 ns
            empty dictionary         4.84x   6.13x        1.12x 1.00x      6.33 ns
            non-empty dictionary    12.31x   5.15x        1.43x 1.00x     16.30 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         12.77x   6.07x        2.79x 1.00x      0.18 ns
            8-bit character          5.79x   3.37x        1.00x 2.75x      0.54 ns
            11-bit character         3.55x   2.22x        1.00x 1.13x      1.63 ns
            16-bit character         3.55x   2.19x        1.00x 1.79x      1.61 ns
            21-bit character         2.47x   1.48x        1.16x 1.00x      3.05 ns
            copy 7-bit character    12.90x  18.82x        2.84x 1.00x      0.18 ns
            copy 8-bit character     2.09x   2.99x        1.42x 1.00x      1.48 ns
            copy 11-bit character    3.16x   3.06x        2.61x 1.00x      1.84 ns
            copy 16-bit character    1.97x   1.91x        2.33x 1.00x      2.91 ns
            copy 21-bit character    3.07x   3.08x        4.35x 1.00x      2.36 ns
            7-in-16-bit character    9.30x   5.85x        2.58x 1.00x      0.50 ns
            7-in-32-bit character   13.43x   7.67x        1.57x 1.00x      0.44 ns
            11-in-32-bit character   5.14x   2.80x        1.24x 1.00x      1.31 ns
            16-in-32-bit character   3.66x   2.11x        1.00x 1.64x      1.98 ns
            double quote escape      1.17x   1.46x        1.00x 1.14x      2.10 ns
            backslash escape         1.42x   1.37x        1.00x 1.14x      2.07 ns
            character escape         1.51x   1.57x        1.00x 1.13x      2.09 ns
            7-bit escape             2.39x   3.27x        1.00x 1.52x      1.81 ns
            null                     5.55x   6.16x        1.17x 1.00x      3.87 ns
            boolean                  4.55x   5.08x        1.22x 1.00x      4.86 ns
            empty string            11.31x   5.91x        1.45x 1.00x      4.44 ns
            fixed-point float       24.65x  19.63x        2.96x 1.00x      3.53 ns
            scientific float        17.10x  13.71x        1.72x 1.00x     20.61 ns
            minimum float           22.68x  21.56x        1.17x 1.00x     23.76 ns
            maximum float          116.60x 114.94x        1.72x 1.00x     17.73 ns
            32-bit (+) integer      20.07x   6.92x        1.74x 1.00x      3.65 ns
            32-bit (-) integer      21.14x   7.66x        2.51x 1.00x      3.66 ns
            64-bit (+) integer       9.60x   5.25x        2.01x 1.00x     10.61 ns
            64-bit (-) integer       9.34x   4.19x        1.86x 1.00x     10.48 ns
            >64-bit (+) integer      1.00x   1.09x   [#d1]_ DNF 2.04x    126.41 ns
            >64-bit (-) integer      1.07x   1.32x   [#d1]_ DNF 1.00x    110.65 ns
            empty list               4.08x   5.00x        1.04x 1.00x      7.30 ns
            non-empty list          11.07x   4.45x        1.24x 1.00x     11.94 ns
            empty dictionary         4.39x   6.27x        1.14x 1.00x      6.11 ns
            non-empty dictionary    10.97x   4.62x        1.18x 1.00x     17.69 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         25.96x   8.86x        2.70x 1.00x      0.18 ns
            8-bit character          9.00x   4.23x        1.00x 2.83x      0.57 ns
            11-bit character         4.92x   2.56x        1.13x 1.00x      1.25 ns
            16-bit character         4.29x   2.55x        1.00x 1.25x      1.56 ns
            21-bit character         2.87x   1.43x        1.15x 1.00x      3.07 ns
            copy 7-bit character    25.43x  21.21x        2.62x 1.00x      0.18 ns
            copy 8-bit character     3.22x   2.73x        1.28x 1.00x      1.61 ns
            copy 11-bit character    4.69x   4.39x        2.22x 1.00x      1.26 ns
            copy 16-bit character    1.97x   1.96x        1.36x 1.00x      3.54 ns
            copy 21-bit character    2.86x   3.16x        2.41x 1.00x      2.93 ns
            7-in-16-bit character   11.07x   5.26x        2.52x 1.00x      0.50 ns
            7-in-32-bit character   12.49x   4.88x        1.30x 1.00x      0.55 ns
            11-in-32-bit character   4.44x   2.08x        1.05x 1.00x      1.65 ns
            16-in-32-bit character   3.69x   1.81x        1.00x 1.46x      2.05 ns
            double quote escape      1.66x   1.95x        1.00x 1.18x      2.06 ns
            backslash escape         1.78x   1.73x        1.00x 1.18x      2.05 ns
            character escape         1.43x   1.93x        1.00x 1.17x      2.05 ns
            7-bit escape             3.22x   3.30x        1.00x 1.43x      1.87 ns
            null                    11.28x   5.59x        1.12x 1.00x      4.07 ns
            boolean                 10.92x   5.54x        1.25x 1.00x      4.41 ns
            empty string            18.92x   5.77x        1.60x 1.00x      4.63 ns
            fixed-point float       28.34x  14.60x        2.34x 1.00x      4.26 ns
            scientific float        14.84x  12.52x        1.65x 1.00x     20.47 ns
            minimum float           25.00x  23.02x        1.24x 1.00x     23.77 ns
            maximum float          112.57x 109.86x        1.69x 1.00x     17.73 ns
            32-bit (+) integer      31.72x   7.29x        3.19x 1.00x      3.40 ns
            32-bit (-) integer      30.39x   7.80x        3.12x 1.00x      3.47 ns
            64-bit (+) integer      10.91x   4.29x        1.82x 1.00x     10.53 ns
            64-bit (-) integer      12.10x   4.16x        1.87x 1.00x     10.55 ns
            >64-bit (+) integer      1.06x   1.00x   [#e1]_ DNF 1.24x    131.81 ns
            >64-bit (-) integer      1.43x   1.27x   [#e1]_ DNF 1.00x    100.49 ns
            empty list               7.26x   4.78x        1.01x 1.00x      7.31 ns
            non-empty list          15.12x   4.69x        1.00x 1.12x     11.36 ns
            empty dictionary         7.68x   5.48x        1.00x 1.14x      6.86 ns
            non-empty dictionary    21.30x   5.15x        1.44x 1.00x     16.52 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         23.56x   8.71x        2.77x 1.00x      0.18 ns
            8-bit character          9.07x   3.95x        1.00x 2.55x      0.58 ns
            11-bit character         3.21x   2.07x        1.00x 1.05x      1.54 ns
            16-bit character         3.69x   2.58x        1.00x 1.40x      1.56 ns
            21-bit character         2.08x   1.23x        1.02x 1.00x      3.47 ns
            copy 7-bit character    23.97x  19.00x        2.81x 1.00x      0.18 ns
            copy 8-bit character     3.59x   2.90x        1.41x 1.00x      1.48 ns
            copy 11-bit character    3.06x   3.43x        1.77x 1.00x      1.61 ns
            copy 16-bit character    2.58x   2.85x        1.76x 1.00x      2.23 ns
            copy 21-bit character    2.56x   2.49x        2.36x 1.00x      2.82 ns
            7-in-16-bit character    8.42x   4.75x        2.40x 1.00x      0.53 ns
            7-in-32-bit character    9.25x   4.73x        1.18x 1.00x      0.61 ns
            11-in-32-bit character   3.92x   2.07x        1.00x 1.00x      1.65 ns
            16-in-32-bit character   3.29x   1.84x        1.00x 1.58x      2.03 ns
            double quote escape      1.85x   1.75x        1.00x 1.18x      2.03 ns
            backslash escape         2.81x   1.61x        1.00x 1.16x      2.02 ns
            character escape         1.99x   1.62x        1.00x 1.17x      2.02 ns
            7-bit escape             2.98x   2.98x        1.00x 1.41x      1.86 ns
            null                     9.63x   5.91x        1.00x 1.07x      4.35 ns
            boolean                  8.12x   5.57x        1.12x 1.00x      5.64 ns
            empty string            18.85x   7.85x        1.66x 1.00x      4.52 ns
            fixed-point float       29.25x  18.50x        2.57x 1.00x      3.56 ns
            scientific float        13.82x  12.27x        1.62x 1.00x     20.72 ns
            minimum float           22.64x  20.94x        1.15x 1.00x     23.80 ns
            maximum float          116.70x 114.14x        1.54x 1.00x     17.97 ns
            32-bit (+) integer      41.97x  12.53x        4.64x 1.00x      2.28 ns
            32-bit (-) integer      40.24x  13.40x        4.98x 1.00x      2.37 ns
            64-bit (+) integer      10.92x   4.39x        2.04x 1.00x     10.31 ns
            64-bit (-) integer      11.19x   4.84x        2.09x 1.00x     10.22 ns
            >64-bit (+) integer      1.08x   1.00x   [#f1]_ DNF 1.19x    131.39 ns
            >64-bit (-) integer      1.46x   1.31x   [#f1]_ DNF 1.00x     98.45 ns
            empty list               8.15x   6.18x        1.00x 1.12x      6.53 ns
            non-empty list          13.59x   5.21x        1.03x 1.00x     11.46 ns
            empty dictionary         7.89x   6.85x        1.00x 1.10x      6.23 ns
            non-empty dictionary    15.17x   5.05x        1.10x 1.00x     19.94 ns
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
        7-bit character         5.30x  1.74x        1.00x     3.01x      0.71 ns
        8-bit character         4.56x  1.38x        1.00x     9.66x      0.71 ns
        11-bit character        5.86x  1.00x        1.00x     9.06x      0.77 ns
        16-bit character        5.57x  1.00x        1.00x    12.66x      0.77 ns
        21-bit character        5.62x  1.24x        1.00x    16.97x      0.86 ns
        copy 7-bit character    2.51x  2.39x        1.00x     1.43x      1.53 ns
        copy 8-bit character    1.00x  1.00x        1.09x     2.01x      3.36 ns
        copy 11-bit character   1.31x  1.00x        1.31x     2.04x      3.40 ns
        copy 16-bit character   1.26x  1.00x        1.67x     2.85x      3.38 ns
        copy 21-bit character   1.29x  1.00x        2.13x     3.71x      3.75 ns
        7-in-16-bit character   6.21x  1.01x        1.00x     3.73x      0.76 ns
        7-in-32-bit character   6.27x  1.49x        1.00x     3.63x      0.86 ns
        11-in-32-bit character  5.73x  1.19x        1.00x     8.63x      0.86 ns
        16-in-32-bit character  5.74x  1.19x        1.00x    12.22x      0.86 ns
        double quote escape     1.05x  1.21x        1.00x     2.40x      2.71 ns
        backslash escape        1.00x  1.09x        1.07x     2.54x      2.58 ns
        character escape        1.12x  1.12x        1.00x     2.39x      2.73 ns
        7-bit escape            1.07x  1.02x        1.00x     3.94x      4.01 ns
        null                   21.64x 10.15x        1.00x     1.74x      9.46 ns
        boolean                20.87x  9.08x        1.00x     1.76x     10.65 ns
        empty string           14.30x 12.43x        1.00x     1.48x     15.49 ns
        fixed-point float      32.52x 12.54x        1.00x     6.25x     15.14 ns
        scientific float       26.31x 15.11x        1.00x    11.29x     26.96 ns
        minimum float          29.31x 19.79x        1.00x    16.77x     32.37 ns
        maximum float          83.52x 73.40x        1.00x    70.26x     28.27 ns
        32-bit (+) integer     22.11x  7.03x        1.00x     4.73x     15.71 ns
        32-bit (-) integer     20.18x  8.33x        1.00x     4.50x     17.23 ns
        64-bit (+) integer     17.51x  7.24x        1.00x     5.44x     21.04 ns
        64-bit (-) integer     17.36x  7.12x        1.00x     5.40x     21.27 ns
        >64-bit (+) integer     3.53x  1.92x        1.00x     1.43x    111.40 ns
        >64-bit (-) integer     3.38x  1.85x        1.00x     1.40x    116.31 ns
        empty list             27.10x  7.40x        1.00x     1.02x     21.63 ns
        non-empty list         35.64x  6.83x        1.00x     1.14x     31.94 ns
        empty dictionary       34.26x  7.83x        1.00x     1.47x     20.44 ns
        non-empty dictionary   31.48x  8.14x        1.00x     1.30x     50.54 ns
        ====================== ====== ====== ============ ========= ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.24x  1.72x        1.00x     3.03x      0.71 ns
            8-bit character         4.58x  1.38x        1.00x    10.07x      0.70 ns
            11-bit character        5.02x  1.91x        1.00x     9.76x      0.76 ns
            16-bit character        4.94x  1.91x        1.00x    14.74x      0.77 ns
            21-bit character        6.36x  1.21x        1.00x    16.43x      0.85 ns
            copy 7-bit character    2.70x  2.83x        1.00x     1.50x      1.42 ns
            copy 8-bit character    1.09x  1.00x        1.18x     2.34x      2.97 ns
            copy 11-bit character   1.07x  1.00x        1.28x     2.10x      3.56 ns
            copy 16-bit character   1.07x  1.00x        1.58x     3.19x      3.55 ns
            copy 21-bit character   1.44x  1.00x        1.96x     3.69x      3.75 ns
            7-in-16-bit character   5.91x  2.23x        1.00x     3.68x      0.77 ns
            7-in-32-bit character   6.74x  1.50x        1.00x     3.65x      0.86 ns
            11-in-32-bit character  6.42x  1.20x        1.00x     8.60x      0.85 ns
            16-in-32-bit character  6.42x  1.19x        1.00x    12.68x      0.86 ns
            double quote escape     1.12x  1.15x        1.00x     2.63x      2.87 ns
            backslash escape        1.04x  1.00x        1.06x     2.49x      3.18 ns
            character escape        1.22x  1.19x        1.00x     2.55x      3.17 ns
            7-bit escape            1.55x  1.17x        1.00x     3.97x      4.04 ns
            null                   20.05x 10.06x        1.00x     1.66x      9.98 ns
            boolean                19.56x  9.39x        1.00x     1.81x     10.44 ns
            empty string           12.37x 12.15x        1.00x     1.31x     16.12 ns
            fixed-point float      29.09x 11.36x        1.00x     5.54x     16.51 ns
            scientific float       25.73x 15.51x        1.00x    11.42x     27.19 ns
            minimum float          30.59x 21.57x        1.00x    18.73x     32.48 ns
            maximum float          85.57x 73.70x        1.00x    71.89x     28.57 ns
            32-bit (+) integer     21.42x  6.94x        1.00x     4.98x     15.81 ns
            32-bit (-) integer     20.27x  8.56x        1.00x     4.98x     16.74 ns
            64-bit (+) integer     15.62x  6.61x        1.00x     5.10x     23.34 ns
            64-bit (-) integer     15.60x  6.68x        1.00x     5.19x     23.48 ns
            >64-bit (+) integer     3.07x  1.78x        1.00x     1.29x    125.58 ns
            >64-bit (-) integer     3.11x  1.81x        1.00x     1.30x    125.01 ns
            empty list             26.19x  7.47x        1.07x     1.00x     22.00 ns
            non-empty list         37.21x  6.86x        1.00x     1.12x     33.20 ns
            empty dictionary       30.07x  7.45x        1.00x     1.37x     22.12 ns
            non-empty dictionary   28.64x  8.07x        1.00x     1.24x     52.40 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.60x  1.04x        1.00x     2.68x      0.71 ns
            8-bit character         6.96x  1.00x        1.41x    13.40x      0.50 ns
            11-bit character        5.61x  1.61x        1.00x     9.26x      0.76 ns
            16-bit character        5.58x  1.61x        1.00x    16.27x      0.76 ns
            21-bit character        5.84x  1.20x        1.00x    20.12x      0.86 ns
            copy 7-bit character    2.78x  2.34x        1.00x     1.30x      1.44 ns
            copy 8-bit character    1.10x  1.00x        1.12x     2.11x      3.16 ns
            copy 11-bit character   1.31x  1.00x        1.39x     2.17x      3.26 ns
            copy 16-bit character   1.31x  1.00x        1.74x     3.82x      3.26 ns
            copy 21-bit character   1.33x  1.00x        2.22x     4.61x      3.76 ns
            7-in-16-bit character   5.87x  1.91x        1.00x     3.97x      0.77 ns
            7-in-32-bit character   6.49x  1.50x        1.00x     3.85x      0.85 ns
            11-in-32-bit character  5.92x  1.20x        1.00x     8.17x      0.85 ns
            16-in-32-bit character  5.91x  1.20x        1.00x    15.70x      0.85 ns
            double quote escape     1.44x  1.00x        1.15x     2.76x      2.34 ns
            backslash escape        1.68x  1.00x        1.28x     3.07x      2.10 ns
            character escape        1.37x  1.00x        1.05x     2.48x      2.59 ns
            7-bit escape            1.25x  1.00x        1.05x     4.35x      3.81 ns
            null                   16.85x  9.90x        1.00x     2.00x      8.98 ns
            boolean                18.05x  9.61x        1.00x     2.16x      9.30 ns
            empty string           11.15x 12.17x        1.00x     1.69x     14.42 ns
            fixed-point float      29.94x 11.44x        1.00x     6.29x     14.46 ns
            scientific float       23.99x 14.46x        1.00x    11.46x     26.98 ns
            minimum float          27.66x 19.47x        1.00x    17.17x     32.17 ns
            maximum float          88.63x 79.40x        1.00x    78.01x     28.05 ns
            32-bit (+) integer     18.08x  6.87x        1.00x     4.41x     15.16 ns
            32-bit (-) integer     17.33x  7.99x        1.00x     4.47x     15.76 ns
            64-bit (+) integer     13.63x  6.74x        1.00x     4.73x     21.39 ns
            64-bit (-) integer     13.43x  6.70x        1.00x     4.80x     21.76 ns
            >64-bit (+) integer     3.18x  1.96x        1.00x     1.45x     97.25 ns
            >64-bit (-) integer     3.20x  1.95x        1.00x     1.48x     97.51 ns
            empty list             19.84x  6.50x        1.00x     1.05x     22.80 ns
            non-empty list         27.01x  6.36x        1.00x     1.32x     31.39 ns
            empty dictionary       24.45x  7.03x        1.00x     1.41x     21.45 ns
            non-empty dictionary   24.87x  7.52x        1.00x     1.35x     51.88 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         3.02x  1.05x        1.00x     2.56x      0.71 ns
            8-bit character         4.11x  1.00x        1.41x    14.20x      0.50 ns
            11-bit character        4.93x  1.60x        1.00x     9.50x      0.77 ns
            16-bit character        4.96x  1.61x        1.00x    16.20x      0.77 ns
            21-bit character        5.61x  1.20x        1.00x    18.99x      0.86 ns
            copy 7-bit character    1.48x  2.06x        1.00x     1.24x      1.44 ns
            copy 8-bit character    1.00x  1.59x        1.80x     3.57x      1.97 ns
            copy 11-bit character   1.16x  1.00x        1.41x     2.24x      3.27 ns
            copy 16-bit character   1.16x  1.00x        1.75x     3.84x      3.26 ns
            copy 21-bit character   1.19x  1.00x        1.99x     4.36x      3.75 ns
            7-in-16-bit character   4.65x  1.91x        1.00x     3.95x      0.77 ns
            7-in-32-bit character   5.38x  1.50x        1.00x     3.59x      0.86 ns
            11-in-32-bit character  5.69x  1.20x        1.00x     8.42x      0.85 ns
            16-in-32-bit character  5.61x  1.20x        1.00x    15.42x      0.85 ns
            double quote escape     1.00x  1.11x        1.28x     2.98x      2.11 ns
            backslash escape        1.23x  1.00x        1.28x     2.98x      2.11 ns
            character escape        1.09x  1.00x        1.05x     2.42x      2.59 ns
            7-bit escape            1.00x  1.13x        1.21x     4.81x      3.37 ns
            null                   17.92x 11.10x        1.00x     2.10x      8.52 ns
            boolean                20.31x 11.20x        1.00x     2.32x      8.41 ns
            empty string           12.37x 14.10x        1.00x     1.63x     13.69 ns
            fixed-point float      27.53x 11.12x        1.00x     6.21x     15.49 ns
            scientific float       23.82x 14.72x        1.00x    11.91x     27.07 ns
            minimum float          27.11x 19.62x        1.00x    17.03x     32.25 ns
            maximum float          86.23x 77.48x        1.00x    76.64x     28.09 ns
            32-bit (+) integer     21.08x  7.46x        1.00x     5.77x     13.75 ns
            32-bit (-) integer     18.01x  7.62x        1.00x     5.10x     16.13 ns
            64-bit (+) integer     15.03x  6.97x        1.00x     5.71x     20.21 ns
            64-bit (-) integer     15.16x  7.03x        1.00x     5.77x     20.24 ns
            >64-bit (+) integer     2.98x  1.86x        1.00x     1.44x    107.74 ns
            >64-bit (-) integer     2.99x  1.87x        1.00x     1.44x    107.86 ns
            empty list             22.66x  7.26x        1.00x     1.03x     21.41 ns
            non-empty list         30.80x  7.10x        1.00x     1.33x     29.42 ns
            empty dictionary       27.35x  7.80x        1.00x     1.39x     20.01 ns
            non-empty dictionary   26.88x  7.91x        1.00x     1.32x     50.11 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         6.61x  1.76x        1.00x     2.63x      0.69 ns
            8-bit character         6.14x  1.41x        1.00x     9.50x      0.69 ns
            11-bit character        5.41x  1.55x        1.00x     9.65x      0.79 ns
            16-bit character        5.84x  1.65x        1.00x    16.78x      0.83 ns
            21-bit character        9.63x  1.00x        1.73x    29.50x      0.59 ns
            copy 7-bit character    3.16x  2.48x        1.00x     1.29x      1.40 ns
            copy 8-bit character    1.32x  1.00x        1.17x     2.22x      2.97 ns
            copy 11-bit character   1.21x  1.00x        1.24x     1.98x      3.56 ns
            copy 16-bit character   1.20x  1.00x        1.60x     3.42x      3.56 ns
            copy 21-bit character   1.37x  1.00x        2.00x     4.41x      3.77 ns
            7-in-16-bit character   6.20x  1.91x        1.00x     3.28x      0.77 ns
            7-in-32-bit character   7.25x  1.00x        1.21x     3.53x      0.79 ns
            11-in-32-bit character  9.37x  1.00x        1.72x    13.77x      0.56 ns
            16-in-32-bit character  9.40x  1.00x        1.72x    22.14x      0.56 ns
            double quote escape     1.14x  1.23x        1.00x     2.50x      2.67 ns
            backslash escape        1.23x  1.05x        1.00x     2.51x      2.68 ns
            character escape        1.00x  1.21x        1.02x     2.55x      2.62 ns
            7-bit escape            1.26x  1.01x        1.00x     4.06x      4.03 ns
            null                   20.84x  9.18x        1.00x     1.77x      9.30 ns
            boolean                20.72x  8.34x        1.00x     1.84x     10.24 ns
            empty string           14.25x 11.62x        1.00x     1.45x     14.58 ns
            fixed-point float      28.20x  9.74x        1.00x     5.25x     15.63 ns
            scientific float       24.26x 13.66x        1.00x    10.59x     26.33 ns
            minimum float          29.77x 20.69x        1.00x    18.26x     31.52 ns
            maximum float          84.03x 71.57x        1.00x    69.56x     28.81 ns
            32-bit (+) integer     19.87x  5.94x        1.00x     4.08x     16.26 ns
            32-bit (-) integer     18.69x  6.75x        1.00x     3.87x     17.36 ns
            64-bit (+) integer     15.09x  5.81x        1.00x     4.45x     22.66 ns
            64-bit (-) integer     15.12x  5.81x        1.00x     4.53x     22.68 ns
            >64-bit (+) integer     3.69x  1.98x        1.00x     1.38x     99.77 ns
            >64-bit (-) integer     3.68x  2.00x        1.00x     1.40x     99.91 ns
            empty list             24.73x  6.20x        1.02x     1.00x     22.67 ns
            non-empty list         33.06x  5.78x        1.00x     1.15x     31.93 ns
            empty dictionary       27.26x  6.25x        1.00x     1.31x     22.94 ns
            non-empty dictionary   30.84x  7.22x        1.00x     1.28x     51.28 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.95x  1.76x        1.00x     2.63x      0.69 ns
            8-bit character         6.09x  1.41x        1.00x     9.74x      0.69 ns
            11-bit character        4.30x  1.59x        1.00x     9.30x      0.77 ns
            16-bit character        4.35x  1.60x        1.00x    16.37x      0.77 ns
            21-bit character        7.56x  1.00x        1.71x    29.56x      0.56 ns
            copy 7-bit character    2.81x  2.08x        1.00x     1.23x      1.46 ns
            copy 8-bit character    1.41x  1.00x        1.17x     2.22x      3.01 ns
            copy 11-bit character   1.00x  1.07x        1.37x     2.19x      3.32 ns
            copy 16-bit character   1.00x  1.07x        1.71x     3.79x      3.32 ns
            copy 21-bit character   1.28x  1.00x        2.22x     4.99x      3.33 ns
            7-in-16-bit character   4.65x  1.66x        1.00x     3.37x      0.77 ns
            7-in-32-bit character   5.37x  1.00x        1.21x     4.17x      0.79 ns
            11-in-32-bit character  7.74x  1.00x        1.67x    12.34x      0.63 ns
            16-in-32-bit character  7.84x  1.00x        1.73x    22.65x      0.56 ns
            double quote escape     1.23x  1.02x        1.00x     2.45x      2.74 ns
            backslash escape        1.73x  1.00x        1.07x     2.62x      2.56 ns
            character escape        1.43x  1.00x        1.04x     2.59x      2.58 ns
            7-bit escape            1.31x  1.00x        1.14x     4.72x      3.47 ns
            null                   27.63x 10.80x        1.00x     1.73x      9.27 ns
            boolean                27.48x  9.84x        1.00x     1.82x     10.14 ns
            empty string           18.67x 13.81x        1.00x     1.56x     14.11 ns
            fixed-point float      37.96x 10.99x        1.00x     5.27x     15.43 ns
            scientific float       29.29x 13.61x        1.00x    10.20x     26.35 ns
            minimum float          32.32x 19.15x        1.00x    16.40x     31.66 ns
            maximum float          94.41x 79.30x        1.00x    76.98x     27.55 ns
            32-bit (+) integer     25.01x  6.94x        1.00x     4.25x     15.83 ns
            32-bit (-) integer     24.15x  8.19x        1.00x     4.19x     16.44 ns
            64-bit (+) integer     18.01x  6.63x        1.00x     4.49x     22.72 ns
            64-bit (-) integer     17.96x  6.78x        1.00x     4.56x     22.82 ns
            >64-bit (+) integer     4.28x  2.00x        1.00x     1.37x     99.89 ns
            >64-bit (-) integer     4.23x  1.99x        1.00x     1.37x    100.72 ns
            empty list             32.51x  7.02x        1.00x     1.00x     22.94 ns
            non-empty list         39.98x  6.73x        1.00x     1.12x     32.29 ns
            empty dictionary       37.64x  7.40x        1.00x     1.36x     22.02 ns
            non-empty dictionary   38.42x  8.17x        1.00x     1.27x     51.38 ns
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
        outer space            37.42x 10.15x        1.00x      1.28x      0.10 ns
        inner space             7.77x 10.18x        1.00x      1.31x      0.10 ns
        7-bit character         5.79x  4.28x        1.64x      1.00x      0.32 ns
        8-bit character         2.10x  1.81x        1.00x      1.09x      1.65 ns
        11-bit character        2.74x  2.11x        1.00x      1.07x      1.53 ns
        16-bit character        3.75x  3.06x        1.49x      1.00x      1.42 ns
        21-bit character        2.37x  1.91x        1.26x      1.00x      3.02 ns
        copy 7-bit character    3.52x  2.62x        1.00x      1.10x      0.53 ns
        copy 8-bit character    2.11x  1.81x        1.00x      1.46x      1.65 ns
        copy 11-bit character   2.72x  2.11x        1.00x      1.68x      1.53 ns
        copy 16-bit character   2.48x  2.04x        1.00x      1.16x      2.13 ns
        copy 21-bit character   1.91x  1.53x        1.00x      1.30x      3.78 ns
        7-in-16-bit character   4.81x  3.39x        1.00x      1.52x      0.67 ns
        7-in-32-bit character   3.42x  2.15x        1.70x      1.00x      1.11 ns
        11-in-32-bit character  3.64x  2.69x        1.00x      1.31x      1.53 ns
        16-in-32-bit character  3.21x  2.66x        1.00x      1.15x      2.18 ns
        utf-8-sig character     3.66x  2.71x        1.05x      1.00x      0.51 ns
        utf-16le character      1.50x  1.00x        2.19x      1.98x      1.93 ns
        utf-16be character      1.27x  1.00x        1.64x      1.51x      2.25 ns
        utf-32le character      1.47x  1.00x        2.83x      2.36x      3.06 ns
        utf-32be character      1.39x  1.00x        2.58x      2.16x      3.59 ns
        double quote escape     6.09x  5.27x        1.00x      2.43x      1.22 ns
        backslash escape        6.06x  5.22x        1.00x      2.41x      1.21 ns
        character escape        6.21x  5.21x        1.00x      2.40x      1.22 ns
        7-bit escape            4.18x  4.00x        1.00x      1.63x      3.34 ns
        8-bit escape            3.62x  3.52x        1.00x      1.94x      3.90 ns
        11-bit escape           3.27x  3.10x        1.00x      1.64x      4.54 ns
        16-bit escape           3.16x  3.00x        1.00x      1.79x      4.68 ns
        21-bit escape           2.97x  2.82x        1.00x      1.61x      8.79 ns
        null                    2.97x  3.28x        1.00x      1.14x      7.60 ns
        boolean                 2.73x  3.31x        1.00x      1.24x      8.03 ns
        empty string            2.39x  2.81x        1.00x      1.39x     12.59 ns
        fixed-point float       2.36x  1.86x        1.00x      1.05x     44.21 ns
        scientific float        2.60x  2.15x        1.01x      1.00x     42.97 ns
        minimum float           9.12x  8.53x        1.00x      1.09x     46.05 ns
        <minimum float         13.00x 12.40x        1.00x      1.09x     45.94 ns
        maximum float           8.31x  7.66x        1.00x      1.02x     54.87 ns
        >maximum float          1.04x  1.00x [#a2]_ 1.05x [#a3]_ DNF    639.32 ns
        32-bit (+) integer      4.27x  2.32x        1.00x      1.00x     15.29 ns
        32-bit (-) integer      5.07x  2.73x        1.11x      1.00x     13.75 ns
        64-bit (+) integer      2.47x  1.47x        1.00x      1.00x     48.68 ns
        64-bit (-) integer      2.65x  1.57x        1.03x      1.00x     47.98 ns
        >64-bit (+) integer     1.44x  1.14x        1.00x      1.77x    111.16 ns
        >64-bit (-) integer     1.49x  1.14x        1.00x      1.40x    111.37 ns
        empty list              1.22x  1.34x        1.01x      1.00x     61.06 ns
        empty dictionary        1.16x  1.31x        1.01x      1.00x     65.28 ns
        ====================== ====== ====== ============ ========== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            34.79x 10.27x        1.00x      1.29x      0.10 ns
            inner space            13.03x 10.52x        1.00x      1.32x      0.09 ns
            7-bit character         5.59x  4.17x        1.58x      1.00x      0.34 ns
            8-bit character         2.11x  1.82x        1.00x      1.28x      1.64 ns
            11-bit character        3.26x  2.45x        1.00x      1.11x      1.51 ns
            16-bit character        3.92x  3.20x        1.29x      1.00x      1.67 ns
            21-bit character        2.40x  1.84x        1.11x      1.00x      3.40 ns
            copy 7-bit character    3.59x  2.66x        1.00x      1.47x      0.53 ns
            copy 8-bit character    2.12x  1.83x        1.00x      1.99x      1.64 ns
            copy 11-bit character   3.17x  2.40x        1.00x      1.97x      1.56 ns
            copy 16-bit character   2.97x  2.30x        1.00x      1.69x      2.33 ns
            copy 21-bit character   2.38x  1.81x        1.00x      1.57x      3.78 ns
            7-in-16-bit character   5.25x  3.39x        1.00x      1.60x      0.67 ns
            7-in-32-bit character   2.27x  1.26x        1.00x      1.08x      1.89 ns
            11-in-32-bit character  4.23x  3.04x        1.00x      1.82x      1.54 ns
            16-in-32-bit character  3.76x  2.91x        1.00x      1.35x      2.25 ns
            utf-8-sig character     3.56x  2.65x        1.00x      1.02x      0.53 ns
            utf-16le character      1.69x  1.00x        2.01x      1.90x      1.73 ns
            utf-16be character      1.65x  1.00x        1.96x      1.84x      1.85 ns
            utf-32le character      1.48x  1.00x        2.30x      2.00x      4.00 ns
            utf-32be character      1.54x  1.00x        2.53x      2.12x      3.53 ns
            double quote escape     7.02x  5.20x        1.00x      2.51x      1.20 ns
            backslash escape        7.07x  5.38x        1.00x      2.53x      1.20 ns
            character escape        6.63x  5.27x        1.00x      2.49x      1.21 ns
            7-bit escape            4.88x  4.08x        1.00x      1.56x      3.34 ns
            8-bit escape            4.17x  3.46x        1.00x      2.02x      3.90 ns
            11-bit escape           3.70x  3.04x        1.00x      1.63x      4.56 ns
            16-bit escape           3.42x  2.81x        1.00x      1.67x      4.90 ns
            21-bit escape           3.34x  2.79x        1.00x      1.59x      8.75 ns
            null                    2.67x  3.26x        1.00x      1.35x      7.73 ns
            boolean                 2.58x  3.29x        1.00x      1.09x      8.18 ns
            empty string            2.77x  2.52x        1.00x      1.22x     13.69 ns
            fixed-point float       2.41x  1.84x        1.04x      1.00x     42.82 ns
            scientific float        2.79x  2.29x        1.11x      1.00x     39.90 ns
            minimum float          10.30x  9.79x        1.01x      1.00x     45.70 ns
            <minimum float         15.10x 16.84x        1.00x      1.00x     45.87 ns
            maximum float           8.92x  8.44x        1.00x      1.01x     55.19 ns
            >maximum float          1.03x  1.00x [#b2]_ 1.03x [#b3]_ DNF    738.17 ns
            32-bit (+) integer      3.65x  2.09x        1.00x      1.00x     17.55 ns
            32-bit (-) integer      4.34x  2.47x        1.00x      1.06x     15.30 ns
            64-bit (+) integer      2.33x  1.54x        1.00x      1.00x     46.89 ns
            64-bit (-) integer      2.39x  1.62x        1.00x      1.00x     47.07 ns
            >64-bit (+) integer     1.31x  1.13x        1.00x      1.75x    113.86 ns
            >64-bit (-) integer     1.28x  1.16x        1.00x      1.35x    113.58 ns
            empty list              1.18x  1.32x        1.01x      1.00x     63.60 ns
            empty dictionary        1.19x  1.28x        1.01x      1.00x     64.92 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            29.55x  9.22x        1.00x      1.18x      0.11 ns
            inner space             7.58x 10.07x        1.00x      1.41x      0.10 ns
            7-bit character         5.29x  2.59x        1.51x      1.00x      0.35 ns
            8-bit character         2.23x  1.65x        1.00x      1.42x      1.66 ns
            11-bit character        2.61x  2.28x        1.00x      1.27x      1.52 ns
            16-bit character        2.74x  2.48x        1.16x      1.00x      1.85 ns
            21-bit character        1.92x  1.79x        1.00x      1.03x      3.76 ns
            copy 7-bit character    3.56x  1.74x        1.00x      1.36x      0.53 ns
            copy 8-bit character    2.26x  1.68x        1.00x      2.01x      1.65 ns
            copy 11-bit character   2.61x  2.31x        1.00x      1.89x      1.51 ns
            copy 16-bit character   2.42x  2.19x        1.00x      1.50x      2.10 ns
            copy 21-bit character   1.89x  1.74x        1.00x      1.49x      3.87 ns
            7-in-16-bit character   3.98x  3.28x        1.00x      1.63x      0.69 ns
            7-in-32-bit character   1.76x  1.50x        1.00x      1.05x      1.91 ns
            11-in-32-bit character  3.47x  3.11x        1.00x      1.49x      1.55 ns
            16-in-32-bit character  3.14x  2.90x        1.00x      1.53x      2.18 ns
            utf-8-sig character     3.50x  1.70x        1.00x      1.01x      0.53 ns
            utf-16le character      1.28x  1.00x        2.00x      2.04x      1.74 ns
            utf-16be character      1.25x  1.00x        1.93x      1.94x      1.93 ns
            utf-32le character      1.13x  1.00x        2.48x      2.32x      3.78 ns
            utf-32be character      1.15x  1.00x        2.64x      2.44x      3.53 ns
            double quote escape     6.23x  5.11x        1.00x      3.11x      1.20 ns
            backslash escape        6.34x  5.10x        1.00x      3.14x      1.19 ns
            character escape        5.40x  4.94x        1.00x      3.04x      1.23 ns
            7-bit escape            3.69x  3.62x        1.00x      1.63x      3.83 ns
            8-bit escape            2.91x  2.86x        1.00x      1.82x      4.84 ns
            11-bit escape           3.04x  2.98x        1.00x      1.77x      4.73 ns
            16-bit escape           2.44x  2.38x        1.00x      1.46x      5.88 ns
            21-bit escape           2.70x  2.56x        1.00x      1.61x      9.67 ns
            null                    2.41x  2.85x        1.00x      1.09x      9.43 ns
            boolean                 2.32x  2.95x        1.01x      1.00x      9.26 ns
            empty string            2.35x  2.55x        1.00x      1.08x     14.40 ns
            fixed-point float       2.28x  1.87x        1.02x      1.00x     41.72 ns
            scientific float        2.69x  2.37x        1.09x      1.00x     38.57 ns
            minimum float           9.10x  8.68x        1.00x      1.04x     45.15 ns
            <minimum float         13.43x 13.03x        1.00x      1.01x     44.44 ns
            maximum float           8.45x  7.93x        1.00x      1.06x     52.18 ns
            >maximum float          1.04x  1.00x [#c2]_ 1.03x [#c3]_ DNF    640.21 ns
            32-bit (+) integer      4.47x  2.43x        1.00x      1.01x     14.87 ns
            32-bit (-) integer      4.90x  2.56x        1.02x      1.00x     14.50 ns
            64-bit (+) integer      2.30x  1.53x        1.02x      1.00x     46.85 ns
            64-bit (-) integer      2.38x  1.61x        1.04x      1.00x     45.95 ns
            >64-bit (+) integer     1.41x  1.07x        1.00x      1.65x    114.32 ns
            >64-bit (-) integer     1.35x  1.10x        1.00x      1.32x    114.28 ns
            empty list              1.23x  1.37x        1.01x      1.00x     61.97 ns
            empty dictionary        1.12x  1.28x        1.00x      1.01x     70.57 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.12.1

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            29.02x  9.42x        1.00x      1.39x      0.10 ns
            inner space            12.13x  9.76x        1.00x      1.33x      0.10 ns
            7-bit character         5.17x  2.44x        1.52x      1.00x      0.35 ns
            8-bit character         2.39x  1.81x        1.00x      1.43x      1.65 ns
            11-bit character        2.79x  2.01x        1.00x      1.27x      1.53 ns
            16-bit character        3.23x  2.61x        1.48x      1.00x      2.04 ns
            21-bit character        2.25x  1.90x        1.00x      1.17x      3.74 ns
            copy 7-bit character    3.74x  1.76x        1.00x      1.76x      0.53 ns
            copy 8-bit character    2.38x  1.79x        1.00x      1.80x      1.67 ns
            copy 11-bit character   2.77x  2.00x        1.00x      1.68x      1.55 ns
            copy 16-bit character   2.84x  2.30x        1.00x      1.70x      2.21 ns
            copy 21-bit character   2.04x  1.65x        1.00x      1.39x      3.78 ns
            7-in-16-bit character   4.98x  3.25x        1.00x      1.60x      0.69 ns
            7-in-32-bit character   2.22x  1.47x        1.00x      1.05x      1.92 ns
            11-in-32-bit character  3.88x  2.91x        1.00x      1.51x      1.54 ns
            16-in-32-bit character  3.57x  2.94x        1.00x      1.44x      2.32 ns
            utf-8-sig character     3.49x  1.72x        1.00x      1.03x      0.54 ns
            utf-16le character      1.68x  1.00x        2.34x      2.35x      1.78 ns
            utf-16be character      1.57x  1.00x        2.13x      2.15x      2.12 ns
            utf-32le character      1.38x  1.00x        2.40x      2.21x      3.78 ns
            utf-32be character      1.33x  1.00x        2.23x      2.07x      4.24 ns
            double quote escape     5.21x  4.82x        1.00x      3.06x      1.20 ns
            backslash escape        5.22x  4.76x        1.00x      3.07x      1.20 ns
            character escape        5.86x  4.75x        1.00x      3.06x      1.20 ns
            7-bit escape            2.85x  3.44x        1.00x      1.64x      3.81 ns
            8-bit escape            2.21x  2.70x        1.00x      1.86x      4.84 ns
            11-bit escape           2.07x  2.46x        1.00x      1.53x      5.49 ns
            16-bit escape           1.89x  2.27x        1.00x      1.41x      5.97 ns
            21-bit escape           2.41x  2.49x        1.00x      1.50x      9.60 ns
            null                    2.29x  2.72x        1.00x      1.29x      9.15 ns
            boolean                 2.09x  3.04x        1.00x      1.28x      9.15 ns
            empty string            2.27x  2.69x        1.00x      1.21x     13.38 ns
            fixed-point float       2.40x  1.98x        1.05x      1.00x     40.31 ns
            scientific float        2.85x  2.33x        1.08x      1.00x     38.96 ns
            minimum float           9.26x  8.81x        1.01x      1.00x     44.42 ns
            <minimum float         13.60x 13.17x        1.01x      1.00x     43.96 ns
            maximum float           8.69x  8.27x        1.00x      1.05x     50.80 ns
            >maximum float          1.03x  1.00x [#d2]_ 1.04x [#d3]_ DNF    650.27 ns
            32-bit (+) integer      4.78x  2.58x        1.05x      1.00x     13.94 ns
            32-bit (-) integer      5.02x  2.71x        1.05x      1.00x     14.02 ns
            64-bit (+) integer      2.33x  1.56x        1.02x      1.00x     47.05 ns
            64-bit (-) integer      2.40x  1.57x        1.01x      1.00x     47.19 ns
            >64-bit (+) integer     1.39x  1.07x        1.00x      1.76x    111.59 ns
            >64-bit (-) integer     1.34x  1.09x        1.00x      1.38x    112.41 ns
            empty list              1.22x  1.37x        1.00x      1.00x     62.89 ns
            empty dictionary        1.17x  1.33x        1.00x      1.03x     63.19 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            33.61x  8.71x        1.00x      1.29x      0.11 ns
            inner space             7.01x  9.47x        1.00x      1.30x      0.10 ns
            7-bit character         5.15x  2.42x        1.53x      1.00x      0.35 ns
            8-bit character         2.07x  1.50x        1.00x      1.27x      1.67 ns
            11-bit character        2.74x  2.10x        1.00x      1.12x      1.54 ns
            16-bit character        2.90x  2.37x        1.17x      1.00x      1.82 ns
            21-bit character        2.18x  1.83x        1.12x      1.00x      3.42 ns
            copy 7-bit character    3.31x  1.57x        1.00x      1.45x      0.55 ns
            copy 8-bit character    2.09x  1.51x        1.00x      1.78x      1.66 ns
            copy 11-bit character   2.72x  2.10x        1.00x      1.81x      1.54 ns
            copy 16-bit character   2.49x  2.05x        1.00x      1.66x      2.13 ns
            copy 21-bit character   1.95x  1.64x        1.00x      1.45x      3.81 ns
            7-in-16-bit character   4.63x  3.23x        1.00x      1.62x      0.68 ns
            7-in-32-bit character   2.08x  1.47x        1.00x      1.13x      1.92 ns
            11-in-32-bit character  3.69x  2.94x        1.00x      2.07x      1.56 ns
            16-in-32-bit character  3.26x  2.74x        1.00x      1.50x      2.22 ns
            utf-8-sig character     3.51x  1.73x        1.00x      1.04x      0.54 ns
            utf-16le character      1.52x  1.00x        2.09x      2.00x      1.82 ns
            utf-16be character      1.45x  1.00x        1.98x      1.88x      2.06 ns
            utf-32le character      1.25x  1.00x        2.13x      1.91x      4.81 ns
            utf-32be character      1.24x  1.00x        2.10x      1.88x      4.93 ns
            double quote escape     3.96x  3.53x        1.00x      2.20x      1.55 ns
            backslash escape        3.88x  3.49x        1.00x      2.16x      1.57 ns
            character escape        3.79x  3.53x        1.00x      2.20x      1.56 ns
            7-bit escape            3.94x  3.62x        1.00x      1.63x      3.60 ns
            8-bit escape            3.09x  2.82x        1.00x      1.82x      4.59 ns
            11-bit escape           2.97x  2.60x        1.00x      1.51x      5.27 ns
            16-bit escape           3.02x  2.64x        1.00x      1.71x      5.18 ns
            21-bit escape           2.58x  2.29x        1.00x      1.43x     10.31 ns
            null                    2.39x  2.99x        1.00x      1.30x      9.18 ns
            boolean                 2.44x  3.03x        1.00x      1.08x      9.28 ns
            empty string            2.34x  2.73x        1.00x      1.26x     13.16 ns
            fixed-point float       2.35x  1.89x        1.00x      1.01x     39.42 ns
            scientific float        2.68x  2.24x        1.00x      1.01x     37.97 ns
            minimum float          10.52x 10.20x        1.00x      1.08x     41.27 ns
            <minimum float         15.93x 15.57x        1.00x      1.02x     41.07 ns
            maximum float           9.48x  8.98x        1.00x      1.01x     48.57 ns
            >maximum float          1.02x  1.00x [#e2]_ 1.02x [#e3]_ DNF    716.83 ns
            32-bit (+) integer      4.65x  2.64x        1.28x      1.00x     13.87 ns
            32-bit (-) integer      4.67x  2.68x        1.25x      1.00x     14.27 ns
            64-bit (+) integer      2.52x  1.52x        1.01x      1.00x     44.69 ns
            64-bit (-) integer      2.66x  1.68x        1.06x      1.00x     42.52 ns
            >64-bit (+) integer     1.28x  1.09x        1.00x      1.62x    121.07 ns
            >64-bit (-) integer     1.30x  1.10x        1.00x      1.32x    121.15 ns
            empty list              1.28x  1.40x        1.00x      1.03x     55.21 ns
            empty dictionary        1.24x  1.42x        1.00x      1.03x     56.36 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            44.47x  8.73x        1.00x      1.31x      0.10 ns
            inner space            14.38x  8.52x        1.00x      1.31x      0.10 ns
            7-bit character         4.68x  2.55x        1.60x      1.00x      0.34 ns
            8-bit character         1.96x  1.52x        1.00x      1.42x      1.65 ns
            11-bit character        2.62x  2.14x        1.00x      1.18x      1.52 ns
            16-bit character        2.97x  2.57x        1.18x      1.00x      1.79 ns
            21-bit character        1.84x  1.66x        1.00x      1.02x      3.78 ns
            copy 7-bit character    2.97x  1.60x        1.00x      1.38x      0.53 ns
            copy 8-bit character    1.95x  1.52x        1.00x      1.83x      1.67 ns
            copy 11-bit character   2.59x  2.11x        1.00x      1.83x      1.53 ns
            copy 16-bit character   2.53x  2.18x        1.00x      1.52x      2.10 ns
            copy 21-bit character   1.86x  1.67x        1.00x      1.59x      3.76 ns
            7-in-16-bit character   4.33x  3.28x        1.00x      1.63x      0.67 ns
            7-in-32-bit character   1.85x  1.48x        1.00x      1.04x      1.91 ns
            11-in-32-bit character  3.44x  2.99x        1.00x      1.66x      1.55 ns
            16-in-32-bit character  3.21x  2.88x        1.00x      1.51x      2.19 ns
            utf-8-sig character     3.06x  1.72x        1.01x      1.00x      0.54 ns
            utf-16le character      1.42x  1.00x        2.14x      2.12x      1.73 ns
            utf-16be character      1.36x  1.00x        2.00x      1.96x      2.01 ns
            utf-32le character      1.17x  1.00x        2.18x      2.05x      4.66 ns
            utf-32be character      1.15x  1.00x        2.15x      1.99x      4.75 ns
            double quote escape     5.15x  3.99x        1.00x      1.86x      1.55 ns
            backslash escape        5.08x  4.08x        1.00x      1.86x      1.56 ns
            character escape        5.02x  4.03x        1.00x      1.84x      1.57 ns
            7-bit escape            4.18x  3.63x        1.00x      1.46x      3.59 ns
            8-bit escape            3.24x  2.84x        1.00x      1.81x      4.58 ns
            11-bit escape           2.94x  2.63x        1.00x      1.43x      5.29 ns
            16-bit escape           2.97x  2.68x        1.00x      1.59x      5.16 ns
            21-bit escape           2.56x  2.24x        1.00x      1.39x     10.31 ns
            null                    2.25x  2.53x        1.00x      1.27x      9.19 ns
            boolean                 2.19x  2.76x        1.00x      1.33x      9.31 ns
            empty string            2.30x  2.78x        1.00x      1.20x     13.19 ns
            fixed-point float       2.33x  1.89x        1.00x      1.03x     38.04 ns
            scientific float        2.57x  2.17x        1.00x      1.05x     37.11 ns
            minimum float           9.42x  8.96x        1.00x      1.04x     40.36 ns
            <minimum float         13.96x 13.54x        1.00x      1.11x     40.19 ns
            maximum float           8.53x  7.64x        1.00x      1.04x     47.93 ns
            >maximum float          1.06x  1.00x [#f2]_ 1.07x [#f3]_ DNF    594.61 ns
            32-bit (+) integer      4.38x  2.33x        1.11x      1.00x     14.21 ns
            32-bit (-) integer      5.08x  2.66x        1.27x      1.00x     12.51 ns
            64-bit (+) integer      2.55x  1.59x        1.04x      1.00x     41.60 ns
            64-bit (-) integer      2.64x  1.62x        1.06x      1.00x     41.17 ns
            >64-bit (+) integer     1.27x  1.13x        1.00x      1.68x    117.99 ns
            >64-bit (-) integer     1.29x  1.15x        1.00x      1.30x    118.62 ns
            empty list              1.25x  1.37x        1.00x      1.04x     54.85 ns
            empty dictionary        1.29x  1.46x        1.00x      1.01x     53.12 ns
            ====================== ====== ====== ============ ========== ============

.. warning:: The Python version of :mod:`jsonyx` is up to 93.32x slower for
    encoding, 124.04x for streaming and 84.23x for decoding, so make sure you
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