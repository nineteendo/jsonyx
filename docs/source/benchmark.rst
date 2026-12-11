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
        7-bit character         20.29x   5.72x        2.65x 1.00x      0.19 ns
        8-bit character          7.54x   3.32x        1.00x 2.77x      0.55 ns
        11-bit character         4.14x   1.74x        1.05x 1.00x      1.37 ns
        16-bit character         3.72x   1.68x        1.00x 1.52x      1.60 ns
        21-bit character         3.18x   1.79x        1.75x 1.00x      2.38 ns
        copy 7-bit character    22.10x  13.55x        2.87x 1.00x      0.17 ns
        copy 8-bit character     3.05x   2.41x        1.52x 1.00x      1.38 ns
        copy 11-bit character    4.10x   2.72x        2.09x 1.00x      1.38 ns
        copy 16-bit character    2.46x   1.68x        1.65x 1.00x      2.42 ns
        copy 21-bit character    3.21x   2.79x        3.11x 1.00x      2.36 ns
        7-in-16-bit character   12.74x   4.57x        2.92x 1.00x      0.44 ns
        7-in-32-bit character   13.77x   5.98x        1.50x 1.00x      0.47 ns
        11-in-32-bit character   4.62x   2.24x        1.06x 1.00x      1.41 ns
        16-in-32-bit character   3.73x   2.01x        1.00x 1.65x      1.96 ns
        double quote escape      1.77x   1.50x        1.88x 1.00x      1.81 ns
        backslash escape         1.67x   1.47x        1.70x 1.00x      1.76 ns
        character escape         1.92x   1.38x        1.17x 1.00x      1.76 ns
        7-bit escape             2.95x   2.62x        1.00x 1.27x      1.79 ns
        null                     4.96x   5.48x        1.04x 1.00x      4.80 ns
        boolean                  5.33x   5.69x        1.34x 1.00x      4.89 ns
        empty string             4.97x   5.56x        1.32x 1.00x      5.44 ns
        fixed-point float       22.50x  16.01x        2.20x 1.00x      4.30 ns
        scientific float        14.37x  12.94x        1.56x 1.00x     21.23 ns
        minimum float           22.41x  20.95x        1.09x 1.00x     24.10 ns
        maximum float          107.57x 105.68x        1.68x 1.00x     18.12 ns
        32-bit (+) integer      12.62x   7.80x        1.77x 1.00x      3.62 ns
        32-bit (-) integer      12.31x   7.97x        1.80x 1.00x      3.71 ns
        64-bit (+) integer       7.10x   4.33x        1.92x 1.00x      9.89 ns
        64-bit (-) integer       6.99x   4.64x        1.89x 1.00x      9.91 ns
        >64-bit (+) integer      1.00x   1.02x   [#a1]_ DNF 2.74x     94.44 ns
        >64-bit (-) integer      1.00x   1.06x   [#a1]_ DNF 1.26x     93.92 ns
        empty list               4.71x   5.45x        1.04x 1.00x      6.82 ns
        non-empty list          11.76x   4.21x        1.12x 1.00x     12.16 ns
        empty dictionary         4.19x   5.37x        1.01x 1.00x      7.06 ns
        non-empty dictionary     8.07x   4.06x        1.12x 1.00x     21.46 ns
        ====================== ======= ======= ============ ===== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         20.03x   5.82x        2.50x 1.00x      0.19 ns
            8-bit character          7.40x   3.05x        1.00x 2.48x      0.55 ns
            11-bit character         3.38x   1.53x        1.00x 1.21x      1.53 ns
            16-bit character         3.38x   1.82x        1.00x 1.71x      1.83 ns
            21-bit character         3.35x   2.04x        1.53x 1.00x      2.30 ns
            copy 7-bit character    21.46x  12.25x        2.97x 1.00x      0.18 ns
            copy 8-bit character     2.90x   1.94x        1.50x 1.00x      1.42 ns
            copy 11-bit character    2.78x   1.99x        1.54x 1.00x      1.86 ns
            copy 16-bit character    1.96x   1.50x        1.26x 1.00x      3.15 ns
            copy 21-bit character    2.96x   2.49x        2.53x 1.00x      2.60 ns
            7-in-16-bit character   10.61x   3.88x        2.58x 1.00x      0.50 ns
            7-in-32-bit character   15.69x   6.89x        1.60x 1.00x      0.44 ns
            11-in-32-bit character   5.07x   2.58x        1.28x 1.00x      1.31 ns
            16-in-32-bit character   3.81x   1.99x        1.00x 1.66x      1.96 ns
            double quote escape      1.82x   1.04x        1.83x 1.00x      1.97 ns
            backslash escape         2.04x   1.26x        1.25x 1.00x      1.66 ns
            character escape         2.37x   1.56x        1.37x 1.00x      1.54 ns
            7-bit escape             3.32x   2.54x        1.00x 1.21x      1.81 ns
            null                     4.62x   4.97x        1.00x 1.00x      5.03 ns
            boolean                  4.88x   5.01x        1.26x 1.00x      5.14 ns
            empty string            11.58x   6.25x        1.54x 1.00x      4.75 ns
            fixed-point float       23.09x  17.44x        2.65x 1.00x      4.02 ns
            scientific float        15.13x  14.46x        1.59x 1.00x     20.71 ns
            minimum float           25.62x  24.93x        1.16x 1.00x     24.12 ns
            maximum float          111.43x 113.29x        1.70x 1.00x     18.00 ns
            32-bit (+) integer      13.15x   7.86x        1.60x 1.00x      3.61 ns
            32-bit (-) integer      12.76x   7.84x        1.65x 1.00x      3.71 ns
            64-bit (+) integer       6.84x   4.62x        2.05x 1.00x     10.05 ns
            64-bit (-) integer       6.83x   4.61x        2.10x 1.00x     10.12 ns
            >64-bit (+) integer      1.00x   1.32x   [#b1]_ DNF 2.93x     92.30 ns
            >64-bit (-) integer      1.00x   1.26x   [#b1]_ DNF 1.28x     95.63 ns
            empty list               4.34x   4.97x        1.06x 1.00x      7.28 ns
            non-empty list          11.72x   4.07x        1.13x 1.00x     12.65 ns
            empty dictionary         4.45x   5.88x        1.12x 1.00x      6.55 ns
            non-empty dictionary    10.06x   4.17x        1.24x 1.00x     21.16 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         22.81x   6.07x        2.85x 1.00x      0.18 ns
            8-bit character          9.28x   4.46x        1.00x 3.92x      0.54 ns
            11-bit character         4.52x   1.91x        1.24x 1.00x      1.25 ns
            16-bit character         3.90x   2.08x        1.00x 1.40x      1.71 ns
            21-bit character         3.05x   1.88x        1.66x 1.00x      2.88 ns
            copy 7-bit character    25.35x  12.62x        2.76x 1.00x      0.20 ns
            copy 8-bit character     2.95x   2.06x        1.07x 1.00x      1.96 ns
            copy 11-bit character    4.48x   2.99x        2.27x 1.00x      1.26 ns
            copy 16-bit character    3.05x   2.18x        1.83x 1.00x      2.19 ns
            copy 21-bit character    3.49x   2.95x        3.12x 1.00x      2.37 ns
            7-in-16-bit character   14.26x   6.06x        3.29x 1.00x      0.39 ns
            7-in-32-bit character   15.36x   6.82x        1.57x 1.00x      0.45 ns
            11-in-32-bit character   5.32x   2.32x        1.25x 1.00x      1.18 ns
            16-in-32-bit character   3.92x   2.24x        1.00x 1.56x      2.08 ns
            double quote escape      1.80x   1.31x        1.00x 1.16x      2.08 ns
            backslash escape         1.86x   1.19x        1.00x 1.12x      2.10 ns
            character escape         1.85x   1.17x        1.00x 1.13x      2.09 ns
            7-bit escape             3.08x   2.51x        1.00x 1.41x      1.88 ns
            null                     5.20x   5.46x        1.13x 1.00x      4.34 ns
            boolean                  6.01x   6.01x        1.62x 1.00x      4.08 ns
            empty string            10.09x   5.23x        1.27x 1.00x      5.56 ns
            fixed-point float       23.49x  17.58x        2.92x 1.00x      3.77 ns
            scientific float        14.71x  14.42x        1.64x 1.00x     20.68 ns
            minimum float           20.75x  19.85x        1.04x 1.00x     26.20 ns
            maximum float          141.31x 121.74x        1.73x 1.00x     17.62 ns
            32-bit (+) integer      18.68x   7.73x        1.79x 1.00x      3.61 ns
            32-bit (-) integer      18.52x   7.66x        1.79x 1.00x      3.71 ns
            64-bit (+) integer       6.44x   3.42x        1.65x 1.00x     13.39 ns
            64-bit (-) integer       8.50x   5.26x        2.02x 1.00x     11.75 ns
            >64-bit (+) integer      1.00x   1.00x   [#c1]_ DNF 1.94x    134.19 ns
            >64-bit (-) integer      1.09x   1.29x   [#c1]_ DNF 1.00x    114.09 ns
            empty list               5.11x   5.45x        1.13x 1.00x      7.09 ns
            non-empty list          10.65x   4.28x        1.13x 1.00x     13.04 ns
            empty dictionary         4.87x   6.16x        1.12x 1.00x      6.34 ns
            non-empty dictionary    11.68x   5.14x        1.34x 1.00x     17.35 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         12.76x   6.09x        2.94x 1.00x      0.18 ns
            8-bit character          4.69x   2.93x        1.00x 2.24x      0.66 ns
            11-bit character         3.66x   1.90x        1.00x 1.16x      1.59 ns
            16-bit character         3.53x   1.83x        1.00x 1.80x      1.61 ns
            21-bit character         2.30x   1.38x        1.08x 1.00x      3.29 ns
            copy 7-bit character    13.07x  13.60x        2.87x 1.00x      0.18 ns
            copy 8-bit character     2.10x   2.34x        1.44x 1.00x      1.48 ns
            copy 11-bit character    3.13x   2.37x        1.58x 1.00x      1.85 ns
            copy 16-bit character    1.76x   1.33x        1.24x 1.00x      3.25 ns
            copy 21-bit character    2.83x   2.54x        2.58x 1.00x      2.56 ns
            7-in-16-bit character    9.14x   4.39x        2.53x 1.00x      0.51 ns
            7-in-32-bit character   13.57x   7.03x        1.57x 1.00x      0.44 ns
            11-in-32-bit character   5.16x   2.60x        1.23x 1.00x      1.31 ns
            16-in-32-bit character   3.56x   1.94x        1.00x 1.60x      2.04 ns
            double quote escape      1.19x   1.31x        1.00x 1.15x      2.07 ns
            backslash escape         1.43x   1.23x        1.00x 1.14x      2.07 ns
            character escape         1.32x   1.04x        1.23x 1.00x      2.37 ns
            7-bit escape             2.24x   2.46x        1.00x 1.48x      1.93 ns
            null                     5.93x   7.42x        1.35x 1.00x      3.91 ns
            boolean                  4.66x   4.91x        1.33x 1.00x      4.88 ns
            empty string             9.24x   5.20x        1.24x 1.00x      5.44 ns
            fixed-point float       24.71x  19.93x        2.94x 1.00x      3.55 ns
            scientific float        14.88x  13.90x        1.73x 1.00x     20.52 ns
            minimum float           22.64x  21.53x        1.19x 1.00x     23.84 ns
            maximum float          117.22x 115.64x        1.73x 1.00x     17.71 ns
            32-bit (+) integer      21.47x   7.32x        1.84x 1.00x      3.40 ns
            32-bit (-) integer      21.48x   7.69x        1.84x 1.00x      3.50 ns
            64-bit (+) integer       9.36x   4.07x        1.85x 1.00x     10.45 ns
            64-bit (-) integer       9.35x   4.11x        1.84x 1.00x     10.40 ns
            >64-bit (+) integer      1.00x   1.14x   [#d1]_ DNF 2.16x    119.34 ns
            >64-bit (-) integer      1.08x   1.24x   [#d1]_ DNF 1.00x    112.80 ns
            empty list               4.15x   5.13x        1.00x 1.01x      7.21 ns
            non-empty list          11.13x   4.47x        1.24x 1.00x     11.97 ns
            empty dictionary         4.41x   6.25x        1.11x 1.00x      6.08 ns
            non-empty dictionary    11.01x   5.00x        1.21x 1.00x     17.51 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         25.30x   6.10x        2.61x 1.00x      0.18 ns
            8-bit character          8.51x   3.42x        1.00x 2.67x      0.60 ns
            11-bit character         4.67x   2.10x        1.13x 1.00x      1.26 ns
            16-bit character         4.27x   2.18x        1.00x 1.23x      1.56 ns
            21-bit character         2.51x   1.34x        1.08x 1.00x      3.26 ns
            copy 7-bit character    25.92x  13.59x        2.68x 1.00x      0.18 ns
            copy 8-bit character     3.23x   2.23x        1.28x 1.00x      1.60 ns
            copy 11-bit character    4.71x   3.43x        2.24x 1.00x      1.26 ns
            copy 16-bit character    3.35x   2.54x        1.96x 1.00x      1.99 ns
            copy 21-bit character    3.13x   2.45x        2.56x 1.00x      2.62 ns
            7-in-16-bit character   10.98x   4.14x        2.51x 1.00x      0.51 ns
            7-in-32-bit character   12.44x   5.45x        1.29x 1.00x      0.55 ns
            11-in-32-bit character   4.72x   2.24x        1.00x 1.06x      1.55 ns
            16-in-32-bit character   3.72x   1.87x        1.00x 1.47x      2.05 ns
            double quote escape      1.69x   1.11x        1.00x 1.18x      2.03 ns
            backslash escape         1.77x   1.41x        1.00x 1.16x      2.05 ns
            character escape         1.43x   1.09x        1.00x 1.17x      2.06 ns
            7-bit escape             3.33x   3.24x        1.00x 1.46x      1.82 ns
            null                    11.22x   5.30x        1.17x 1.00x      4.09 ns
            boolean                 10.92x   5.34x        1.36x 1.00x      4.39 ns
            empty string            18.29x   6.21x        1.54x 1.00x      4.63 ns
            fixed-point float       28.30x  14.78x        2.34x 1.00x      4.26 ns
            scientific float        14.71x  12.43x        1.65x 1.00x     20.58 ns
            minimum float           24.88x  23.02x        1.23x 1.00x     23.77 ns
            maximum float          112.30x 109.25x        1.68x 1.00x     17.84 ns
            32-bit (+) integer      31.61x   7.28x        3.17x 1.00x      3.40 ns
            32-bit (-) integer      31.11x   7.64x        3.06x 1.00x      3.48 ns
            64-bit (+) integer      12.19x   3.83x        1.86x 1.00x     10.50 ns
            64-bit (-) integer      11.81x   3.87x        1.87x 1.00x     10.61 ns
            >64-bit (+) integer      1.22x   1.00x   [#e1]_ DNF 1.33x    122.44 ns
            >64-bit (-) integer      1.34x   1.24x   [#e1]_ DNF 1.00x    102.05 ns
            empty list               7.29x   4.76x        1.05x 1.00x      7.28 ns
            non-empty list          16.46x   5.00x        1.00x 1.22x     10.42 ns
            empty dictionary         8.05x   5.78x        1.00x 1.06x      6.44 ns
            non-empty dictionary    21.36x   5.02x        1.43x 1.00x     16.58 ns
            ====================== ======= ======= ============ ===== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ======= ============ ===== ============
            case                      json  jsonyx fastsimdjson rjson fastest time
            ====================== ======= ======= ============ ===== ============
            7-bit character         23.69x   6.83x        2.84x 1.00x      0.18 ns
            8-bit character          7.89x   3.01x        1.00x 2.22x      0.67 ns
            11-bit character         3.21x   1.71x        1.00x 1.05x      1.53 ns
            16-bit character         3.38x   2.03x        1.00x 1.28x      1.70 ns
            21-bit character         2.06x   1.25x        1.01x 1.00x      3.50 ns
            copy 7-bit character    24.23x  14.19x        2.84x 1.00x      0.18 ns
            copy 8-bit character     3.25x   2.19x        1.29x 1.00x      1.64 ns
            copy 11-bit character    3.04x   2.61x        1.75x 1.00x      1.61 ns
            copy 16-bit character    2.71x   2.35x        1.86x 1.00x      2.20 ns
            copy 21-bit character    2.56x   2.09x        2.36x 1.00x      2.83 ns
            7-in-16-bit character    8.40x   3.83x        2.41x 1.00x      0.53 ns
            7-in-32-bit character    9.37x   4.86x        1.17x 1.00x      0.60 ns
            11-in-32-bit character   4.05x   2.21x        1.00x 1.04x      1.58 ns
            16-in-32-bit character   3.26x   1.98x        1.00x 1.56x      2.05 ns
            double quote escape      1.84x   1.22x        1.00x 1.18x      2.03 ns
            backslash escape         2.34x   1.46x        1.00x 1.16x      2.02 ns
            character escape         1.79x   1.15x        1.00x 1.05x      2.24 ns
            7-bit escape             3.14x   3.28x        1.00x 1.49x      1.76 ns
            null                     9.74x   6.30x        1.01x 1.00x      4.33 ns
            boolean                  8.95x   6.22x        1.13x 1.00x      4.87 ns
            empty string            18.77x   7.84x        1.38x 1.00x      4.55 ns
            fixed-point float       32.62x  18.57x        2.57x 1.00x      3.55 ns
            scientific float        14.15x  12.18x        1.63x 1.00x     20.72 ns
            minimum float           23.14x  21.05x        1.09x 1.00x     23.96 ns
            maximum float          117.62x 115.48x        1.66x 1.00x     18.00 ns
            32-bit (+) integer      44.04x  13.17x        4.74x 1.00x      2.28 ns
            32-bit (-) integer      39.74x  12.31x        4.65x 1.00x      2.60 ns
            64-bit (+) integer      10.89x   7.30x        2.04x 1.00x     11.54 ns
            64-bit (-) integer      12.49x   5.23x        2.15x 1.00x     11.20 ns
            >64-bit (+) integer      1.00x   1.00x   [#f1]_ DNF 1.17x    149.35 ns
            >64-bit (-) integer      1.52x   1.34x   [#f1]_ DNF 1.00x     99.48 ns
            empty list               8.05x   6.12x        1.00x 1.09x      6.68 ns
            non-empty list          13.45x   5.23x        1.06x 1.00x     11.46 ns
            empty dictionary         7.83x   6.55x        1.00x 1.05x      6.52 ns
            non-empty dictionary    14.49x   5.10x        1.13x 1.00x     19.79 ns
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
        7-bit character         5.24x  1.05x        1.00x     3.00x      0.70 ns
        8-bit character         5.06x  1.00x        1.11x    10.36x      0.63 ns
        11-bit character        6.76x  1.00x        1.20x    10.83x      0.64 ns
        16-bit character        6.68x  1.00x        1.20x    15.04x      0.64 ns
        21-bit character        6.27x  1.00x        1.12x    18.28x      0.77 ns
        copy 7-bit character    2.56x  1.40x        1.00x     1.48x      1.44 ns
        copy 8-bit character    1.50x  1.00x        1.66x     3.02x      2.15 ns
        copy 11-bit character   2.13x  1.00x        2.21x     3.46x      2.01 ns
        copy 16-bit character   2.13x  1.00x        2.88x     4.82x      2.01 ns
        copy 21-bit character   1.62x  1.00x        2.77x     4.67x      3.00 ns
        7-in-16-bit character   6.21x  1.00x        1.00x     3.73x      0.76 ns
        7-in-32-bit character   6.31x  1.06x        1.00x     3.62x      0.85 ns
        11-in-32-bit character  6.39x  1.00x        1.11x     9.82x      0.77 ns
        16-in-32-bit character  6.36x  1.00x        1.11x    13.56x      0.77 ns
        double quote escape     1.43x  1.00x        1.36x     3.27x      1.99 ns
        backslash escape        1.53x  1.00x        1.79x     3.86x      1.69 ns
        character escape        1.74x  1.00x        1.70x     3.70x      1.75 ns
        7-bit escape            1.64x  1.00x        1.52x     6.15x      2.63 ns
        null                   21.71x 10.31x        1.00x     1.80x      9.45 ns
        boolean                21.11x  9.12x        1.00x     1.77x     10.66 ns
        empty string           14.39x 12.36x        1.00x     1.48x     15.55 ns
        fixed-point float      32.64x 12.48x        1.00x     6.28x     15.16 ns
        scientific float       25.07x 14.12x        1.00x    10.77x     28.69 ns
        minimum float          27.73x 18.73x        1.00x    15.82x     34.34 ns
        maximum float          84.30x 73.33x        1.00x    71.53x     28.20 ns
        32-bit (+) integer     22.06x  6.92x        1.00x     4.76x     15.83 ns
        32-bit (-) integer     20.66x  8.45x        1.00x     4.48x     17.01 ns
        64-bit (+) integer     17.38x  7.16x        1.00x     5.37x     21.29 ns
        64-bit (-) integer     17.64x  7.23x        1.00x     5.65x     21.04 ns
        >64-bit (+) integer     3.48x  1.90x        1.00x     1.43x    113.57 ns
        >64-bit (-) integer     3.52x  1.93x        1.00x     1.43x    111.90 ns
        empty list             27.01x  7.38x        1.00x     1.01x     21.85 ns
        non-empty list         35.35x  6.86x        1.00x     1.17x     31.75 ns
        empty dictionary       34.50x  7.89x        1.00x     1.47x     20.49 ns
        non-empty dictionary   31.51x  8.18x        1.00x     1.32x     50.80 ns
        ====================== ====== ====== ============ ========= ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.25x  1.05x        1.00x     3.03x      0.70 ns
            8-bit character         5.58x  1.00x        1.22x    11.96x      0.58 ns
            11-bit character        6.49x  1.00x        1.30x    12.54x      0.59 ns
            16-bit character        6.42x  1.00x        1.30x    19.27x      0.59 ns
            21-bit character        6.30x  1.34x        1.00x    16.05x      0.86 ns
            copy 7-bit character    2.58x  1.24x        1.00x     1.48x      1.43 ns
            copy 8-bit character    1.93x  1.00x        2.11x     4.16x      1.66 ns
            copy 11-bit character   1.93x  1.00x        2.41x     3.80x      1.96 ns
            copy 16-bit character   1.93x  1.00x        2.95x     5.79x      1.96 ns
            copy 21-bit character   1.56x  1.00x        2.14x     4.07x      3.46 ns
            7-in-16-bit character   5.89x  1.00x        1.00x     3.69x      0.76 ns
            7-in-32-bit character   6.76x  1.22x        1.00x     3.66x      0.85 ns
            11-in-32-bit character  6.44x  1.34x        1.00x     8.62x      0.85 ns
            16-in-32-bit character  6.45x  1.36x        1.00x    12.86x      0.85 ns
            double quote escape     2.43x  1.00x        2.04x     5.38x      1.33 ns
            backslash escape        2.19x  1.00x        1.95x     5.04x      1.39 ns
            character escape        2.13x  1.00x        1.75x     4.50x      1.55 ns
            7-bit escape            2.03x  1.00x        1.62x     6.49x      2.49 ns
            null                   18.85x  9.49x        1.00x     1.65x     10.28 ns
            boolean                19.34x  9.19x        1.00x     1.75x     10.71 ns
            empty string           12.51x 12.17x        1.00x     1.34x     16.06 ns
            fixed-point float      29.15x 11.39x        1.00x     5.54x     16.53 ns
            scientific float       25.73x 14.94x        1.00x    11.72x     27.23 ns
            minimum float          30.44x 21.84x        1.00x    18.85x     32.58 ns
            maximum float          78.31x 67.23x        1.00x    65.94x     31.41 ns
            32-bit (+) integer     21.91x  6.86x        1.00x     5.10x     15.69 ns
            32-bit (-) integer     20.53x  8.28x        1.00x     4.93x     16.80 ns
            64-bit (+) integer     15.27x  6.42x        1.00x     4.92x     24.08 ns
            64-bit (-) integer     15.52x  6.38x        1.00x     5.26x     23.73 ns
            >64-bit (+) integer     2.52x  1.46x        1.00x     1.06x    155.08 ns
            >64-bit (-) integer     2.50x  1.43x        1.00x     1.09x    157.33 ns
            empty list             25.84x  7.22x        1.05x     1.00x     22.42 ns
            non-empty list         34.34x  6.61x        1.00x     1.12x     32.78 ns
            empty dictionary       26.94x  6.58x        1.00x     1.20x     24.97 ns
            non-empty dictionary   28.10x  7.91x        1.00x     1.22x     53.49 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.58x  1.04x        1.00x     2.66x      0.71 ns
            8-bit character         5.46x  1.00x        1.11x    10.49x      0.64 ns
            11-bit character        6.69x  1.00x        1.20x    11.06x      0.64 ns
            16-bit character        6.66x  1.00x        1.19x    19.34x      0.64 ns
            21-bit character        6.46x  1.00x        1.11x    22.40x      0.77 ns
            copy 7-bit character    2.74x  1.40x        1.00x     1.31x      1.44 ns
            copy 8-bit character    1.61x  1.00x        1.65x     3.08x      2.16 ns
            copy 11-bit character   2.12x  1.00x        2.26x     3.51x      2.01 ns
            copy 16-bit character   2.13x  1.00x        3.01x     6.24x      2.00 ns
            copy 21-bit character   1.67x  1.00x        2.70x     5.74x      3.02 ns
            7-in-16-bit character   5.92x  1.00x        1.00x     3.78x      0.77 ns
            7-in-32-bit character   6.48x  1.06x        1.00x     3.65x      0.86 ns
            11-in-32-bit character  6.55x  1.00x        1.11x     9.11x      0.77 ns
            16-in-32-bit character  6.60x  1.00x        1.12x    17.41x      0.77 ns
            double quote escape     1.70x  1.00x        1.57x     3.23x      1.99 ns
            backslash escape        2.06x  1.00x        1.60x     3.73x      1.72 ns
            character escape        2.00x  1.00x        1.55x     3.65x      1.76 ns
            7-bit escape            1.82x  1.00x        1.51x     6.28x      2.63 ns
            null                   17.18x  9.11x        1.00x     2.04x      9.75 ns
            boolean                23.09x 10.91x        1.00x     2.10x      9.62 ns
            empty string           11.76x 11.39x        1.00x     1.38x     17.94 ns
            fixed-point float      34.71x 12.71x        1.00x     6.14x     14.89 ns
            scientific float       24.36x 14.01x        1.00x    11.15x     27.82 ns
            minimum float          28.42x 19.54x        1.00x    17.29x     32.21 ns
            maximum float          90.80x 79.50x        1.00x    78.32x     28.02 ns
            32-bit (+) integer     19.42x  6.55x        1.00x     4.35x     15.37 ns
            32-bit (-) integer     18.04x  7.46x        1.00x     4.35x     16.29 ns
            64-bit (+) integer     14.44x  6.61x        1.00x     4.71x     21.64 ns
            64-bit (-) integer     14.28x  6.53x        1.00x     4.85x     21.69 ns
            >64-bit (+) integer     3.37x  1.91x        1.00x     1.45x     98.15 ns
            >64-bit (-) integer     3.28x  1.84x        1.00x     1.43x    101.36 ns
            empty list             20.60x  6.52x        1.00x     1.05x     22.82 ns
            non-empty list         27.53x  6.16x        1.00x     1.28x     32.34 ns
            empty dictionary       24.87x  7.06x        1.00x     1.42x     21.19 ns
            non-empty dictionary   23.87x  7.54x        1.00x     1.34x     52.01 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         3.03x  1.05x        1.00x     2.55x      0.70 ns
            8-bit character         3.18x  1.00x        1.11x    11.11x      0.63 ns
            11-bit character        5.93x  1.00x        1.20x    11.40x      0.64 ns
            16-bit character        5.92x  1.00x        1.20x    19.37x      0.64 ns
            21-bit character        6.22x  1.00x        1.11x    21.17x      0.77 ns
            copy 7-bit character    1.44x  1.37x        1.00x     1.22x      1.47 ns
            copy 8-bit character    1.00x  1.03x        1.71x     3.35x      2.10 ns
            copy 11-bit character   1.90x  1.00x        2.35x     3.69x      2.00 ns
            copy 16-bit character   1.89x  1.00x        2.83x     6.20x      2.03 ns
            copy 21-bit character   1.49x  1.00x        2.47x     5.44x      3.01 ns
            7-in-16-bit character   4.64x  1.00x        1.00x     3.67x      0.77 ns
            7-in-32-bit character   6.19x  1.06x        1.00x     3.60x      0.86 ns
            11-in-32-bit character  6.28x  1.00x        1.12x     9.57x      0.77 ns
            16-in-32-bit character  6.86x  1.00x        1.17x    19.55x      0.77 ns
            double quote escape     1.07x  1.00x        1.35x     3.18x      1.98 ns
            backslash escape        1.53x  1.00x        1.57x     3.70x      1.71 ns
            character escape        1.60x  1.00x        1.55x     3.61x      1.75 ns
            7-bit escape            1.28x  1.00x        1.52x     6.11x      2.63 ns
            null                   17.92x 11.04x        1.00x     2.07x      8.63 ns
            boolean                20.45x 11.32x        1.00x     2.31x      8.42 ns
            empty string           12.43x 13.62x        1.00x     1.62x     13.74 ns
            fixed-point float      27.82x 11.91x        1.00x     6.18x     15.48 ns
            scientific float       23.67x 15.18x        1.00x    11.60x     27.14 ns
            minimum float          27.24x 19.78x        1.00x    17.06x     32.20 ns
            maximum float          86.47x 77.95x        1.00x    76.52x     27.98 ns
            32-bit (+) integer     21.23x  7.54x        1.00x     5.88x     13.68 ns
            32-bit (-) integer     18.13x  7.75x        1.00x     5.12x     16.09 ns
            64-bit (+) integer     15.11x  7.05x        1.00x     5.79x     20.33 ns
            64-bit (-) integer     15.26x  7.13x        1.00x     5.81x     20.33 ns
            >64-bit (+) integer     3.00x  1.89x        1.00x     1.42x    108.44 ns
            >64-bit (-) integer     2.97x  1.86x        1.00x     1.45x    110.35 ns
            empty list             21.97x  7.00x        1.00x     1.01x     22.04 ns
            non-empty list         30.42x  7.11x        1.00x     1.33x     29.58 ns
            empty dictionary       26.90x  7.62x        1.00x     1.36x     20.45 ns
            non-empty dictionary   26.30x  7.92x        1.00x     1.33x     50.26 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         6.42x  1.09x        1.00x     2.61x      0.69 ns
            8-bit character         5.78x  1.00x        1.24x    14.77x      0.69 ns
            11-bit character        6.79x  1.00x        1.20x    11.11x      0.64 ns
            16-bit character        6.70x  1.00x        1.20x    19.10x      0.64 ns
            21-bit character        8.08x  1.00x        1.50x    25.75x      0.64 ns
            copy 7-bit character    3.16x  1.46x        1.00x     1.29x      1.40 ns
            copy 8-bit character    1.82x  1.00x        1.61x     3.04x      2.16 ns
            copy 11-bit character   1.84x  1.00x        1.92x     3.04x      2.32 ns
            copy 16-bit character   1.85x  1.00x        2.39x     5.27x      2.31 ns
            copy 21-bit character   1.92x  1.00x        2.71x     6.19x      2.68 ns
            7-in-16-bit character   6.18x  1.00x        1.00x     3.28x      0.77 ns
            7-in-32-bit character   7.26x  1.00x        1.22x     3.53x      0.79 ns
            11-in-32-bit character  8.23x  1.00x        1.50x    12.00x      0.64 ns
            16-in-32-bit character  8.21x  1.00x        1.51x    19.36x      0.64 ns
            double quote escape     1.96x  1.00x        1.72x     4.30x      1.55 ns
            backslash escape        1.50x  1.00x        1.22x     3.06x      2.19 ns
            character escape        1.68x  1.00x        1.72x     4.30x      1.55 ns
            7-bit escape            1.52x  1.00x        1.20x     4.84x      3.37 ns
            null                   21.09x  9.13x        1.00x     1.76x      9.34 ns
            boolean                21.94x  8.31x        1.00x     1.83x     10.31 ns
            empty string           14.06x 11.66x        1.00x     1.45x     14.94 ns
            fixed-point float      28.35x  9.52x        1.00x     5.16x     15.98 ns
            scientific float       25.46x 13.59x        1.00x    10.63x     26.43 ns
            minimum float          30.17x 20.61x        1.00x    18.20x     31.65 ns
            maximum float          81.89x 78.79x        1.00x    67.17x     29.80 ns
            32-bit (+) integer     20.17x  5.91x        1.00x     3.99x     16.42 ns
            32-bit (-) integer     19.00x  6.75x        1.00x     3.92x     17.41 ns
            64-bit (+) integer     15.06x  5.61x        1.00x     4.46x     22.94 ns
            64-bit (-) integer     13.85x  5.04x        1.00x     4.26x     26.59 ns
            >64-bit (+) integer     3.33x  1.70x        1.00x     1.26x    122.80 ns
            >64-bit (-) integer     3.67x  1.69x        1.00x     1.32x    111.70 ns
            empty list             26.66x  6.59x        1.12x     1.00x     22.71 ns
            non-empty list         31.72x  5.78x        1.00x     1.11x     32.99 ns
            empty dictionary       27.35x  6.22x        1.00x     1.32x     23.02 ns
            non-empty dictionary   30.63x  7.08x        1.00x     1.27x     51.68 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.88x  1.24x        1.00x     2.61x      0.69 ns
            8-bit character         6.04x  1.01x        1.00x     9.70x      0.69 ns
            11-bit character        5.20x  1.00x        1.20x    11.19x      0.64 ns
            16-bit character        5.60x  1.00x        1.20x    19.49x      0.64 ns
            21-bit character        6.66x  1.00x        1.50x    25.74x      0.64 ns
            copy 7-bit character    2.87x  1.50x        1.00x     1.26x      1.43 ns
            copy 8-bit character    1.90x  1.00x        1.66x     2.99x      2.23 ns
            copy 11-bit character   1.48x  1.00x        2.04x     3.22x      2.24 ns
            copy 16-bit character   1.49x  1.00x        2.52x     5.61x      2.24 ns
            copy 21-bit character   1.86x  1.00x        4.00x     8.43x      2.27 ns
            7-in-16-bit character   5.51x  1.02x        1.00x     3.51x      0.81 ns
            7-in-32-bit character   6.05x  1.00x        1.18x     3.74x      0.81 ns
            11-in-32-bit character  6.65x  1.00x        1.50x    12.16x      0.64 ns
            16-in-32-bit character  6.63x  1.00x        1.50x    19.76x      0.64 ns
            double quote escape     1.92x  1.00x        1.52x     3.83x      1.75 ns
            backslash escape        2.01x  1.00x        1.19x     3.04x      2.23 ns
            character escape        2.10x  1.00x        1.52x     3.83x      1.75 ns
            7-bit escape            1.23x  1.00x        1.08x     4.42x      3.70 ns
            null                   27.47x 10.67x        1.00x     1.72x      9.31 ns
            boolean                27.68x  9.86x        1.00x     1.82x     10.08 ns
            empty string           18.76x 14.22x        1.00x     1.57x     14.01 ns
            fixed-point float      38.42x 10.98x        1.00x     5.29x     15.38 ns
            scientific float       30.06x 13.79x        1.00x    10.36x     26.43 ns
            minimum float          32.89x 19.45x        1.00x    16.55x     31.81 ns
            maximum float          95.36x 80.10x        1.00x    77.57x     27.51 ns
            32-bit (+) integer     24.85x  6.90x        1.00x     4.25x     15.87 ns
            32-bit (-) integer     24.16x  8.14x        1.00x     4.18x     16.40 ns
            64-bit (+) integer     17.27x  6.23x        1.00x     4.33x     23.87 ns
            64-bit (-) integer     18.20x  6.71x        1.00x     4.70x     22.65 ns
            >64-bit (+) integer     4.21x  1.94x        1.00x     1.35x    101.50 ns
            >64-bit (-) integer     4.27x  1.96x        1.00x     1.39x    100.47 ns
            empty list             32.53x  7.05x        1.01x     1.00x     22.95 ns
            non-empty list         39.73x  6.66x        1.00x     1.12x     32.30 ns
            empty dictionary       36.71x  7.19x        1.00x     1.34x     22.48 ns
            non-empty dictionary   37.64x  7.99x        1.00x     1.24x     52.28 ns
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
        outer space            37.41x 10.16x        1.00x      1.29x      0.10 ns
        inner space             7.77x 10.30x        1.00x      1.31x      0.10 ns
        7-bit character         5.96x  2.88x        1.69x      1.00x      0.32 ns
        8-bit character         2.10x  1.54x        1.00x      1.10x      1.66 ns
        11-bit character        2.59x  2.00x        1.00x      1.00x      1.62 ns
        16-bit character        3.79x  3.12x        1.51x      1.00x      1.42 ns
        21-bit character        2.40x  2.07x        1.26x      1.00x      3.02 ns
        copy 7-bit character    3.51x  1.72x        1.00x      1.28x      0.53 ns
        copy 8-bit character    2.21x  1.73x        1.00x      1.90x      1.67 ns
        copy 11-bit character   2.68x  2.05x        1.00x      1.51x      1.58 ns
        copy 16-bit character   2.52x  2.06x        1.00x      1.18x      2.13 ns
        copy 21-bit character   1.90x  1.65x        1.00x      1.21x      3.81 ns
        7-in-16-bit character   4.72x  3.33x        1.00x      1.50x      0.68 ns
        7-in-32-bit character   2.00x  1.50x        1.00x      1.09x      1.91 ns
        11-in-32-bit character  3.70x  2.89x        1.00x      1.24x      1.60 ns
        16-in-32-bit character  3.21x  2.77x        1.00x      1.14x      2.19 ns
        utf-8-sig character     3.82x  1.77x        1.06x      1.00x      0.52 ns
        utf-16le character      1.58x  1.00x        2.00x      1.85x      1.74 ns
        utf-16be character      1.51x  1.00x        1.94x      1.79x      1.90 ns
        utf-32le character      1.27x  1.00x        2.46x      2.05x      3.54 ns
        utf-32be character      1.23x  1.00x        2.26x      1.93x      4.08 ns
        double quote escape     5.91x  5.20x        1.00x      2.37x      1.24 ns
        backslash escape        6.03x  5.27x        1.00x      4.05x      1.22 ns
        character escape        6.18x  5.34x        1.00x      3.18x      1.22 ns
        7-bit escape            4.14x  4.13x        1.00x      1.60x      3.41 ns
        8-bit escape            3.63x  3.59x        1.00x      1.99x      3.91 ns
        11-bit escape           3.22x  3.12x        1.00x      1.68x      4.62 ns
        16-bit escape           3.14x  3.01x        1.00x      1.71x      4.71 ns
        21-bit escape           3.00x  2.88x        1.00x      1.59x      8.79 ns
        null                    2.88x  3.37x        1.00x      1.45x      7.58 ns
        boolean                 3.00x  3.59x        1.00x      1.40x      8.07 ns
        empty string            2.44x  2.81x        1.00x      1.31x     12.62 ns
        fixed-point float       2.33x  1.80x        1.00x      1.03x     44.02 ns
        scientific float        2.60x  2.13x        1.01x      1.00x     43.01 ns
        minimum float           8.88x  8.36x        1.00x      1.09x     46.15 ns
        <minimum float         12.80x 12.22x        1.00x      1.05x     45.88 ns
        maximum float           8.02x  7.80x        1.00x      1.03x     54.63 ns
        >maximum float          1.01x  1.00x [#a2]_ 1.02x [#a3]_ DNF    649.30 ns
        32-bit (+) integer      4.66x  2.60x        1.11x      1.00x     13.81 ns
        32-bit (-) integer      4.89x  2.71x        1.08x      1.00x     14.12 ns
        64-bit (+) integer      2.53x  1.51x        1.00x      1.00x     48.27 ns
        64-bit (-) integer      2.55x  1.60x        1.01x      1.00x     48.09 ns
        >64-bit (+) integer     1.48x  1.11x        1.00x      1.80x    110.31 ns
        >64-bit (-) integer     1.50x  1.15x        1.00x      1.41x    109.95 ns
        empty list              1.25x  1.32x        1.00x      1.03x     61.66 ns
        empty dictionary        1.16x  1.32x        1.00x      1.03x     65.90 ns
        ====================== ====== ====== ============ ========== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            31.81x 10.09x        1.00x      1.18x      0.11 ns
            inner space            12.68x 10.28x        1.00x      1.29x      0.10 ns
            7-bit character         4.79x  2.47x        1.62x      1.00x      0.40 ns
            8-bit character         2.12x  1.56x        1.00x      1.22x      1.83 ns
            11-bit character        3.32x  2.49x        1.00x      1.04x      1.61 ns
            16-bit character        3.90x  3.18x        1.29x      1.00x      1.68 ns
            21-bit character        2.47x  2.02x        1.13x      1.00x      3.34 ns
            copy 7-bit character    3.57x  1.77x        1.00x      1.67x      0.53 ns
            copy 8-bit character    2.12x  1.56x        1.00x      1.80x      1.64 ns
            copy 11-bit character   3.26x  2.49x        1.00x      1.97x      1.51 ns
            copy 16-bit character   3.05x  2.52x        1.00x      1.70x      2.14 ns
            copy 21-bit character   2.16x  1.78x        1.00x      1.58x      3.79 ns
            7-in-16-bit character   5.95x  3.74x        1.21x      1.00x      0.61 ns
            7-in-32-bit character   2.23x  1.49x        1.00x      1.07x      1.92 ns
            11-in-32-bit character  4.26x  3.33x        1.00x      1.81x      1.53 ns
            16-in-32-bit character  3.74x  3.12x        1.00x      1.33x      2.26 ns
            utf-8-sig character     3.52x  1.74x        1.00x      1.01x      0.54 ns
            utf-16le character      1.69x  1.00x        2.14x      1.89x      1.74 ns
            utf-16be character      1.65x  1.00x        1.95x      1.84x      1.85 ns
            utf-32le character      1.30x  1.00x        2.03x      1.76x      4.54 ns
            utf-32be character      1.28x  1.00x        2.07x      1.77x      4.24 ns
            double quote escape     7.06x  4.42x        1.00x      2.46x      1.22 ns
            backslash escape        7.19x  4.47x        1.00x      2.49x      1.21 ns
            character escape        6.70x  4.69x        1.00x      2.50x      1.20 ns
            7-bit escape            4.91x  3.94x        1.00x      1.56x      3.33 ns
            8-bit escape            4.19x  3.29x        1.00x      2.02x      3.95 ns
            11-bit escape           3.69x  3.06x        1.00x      1.67x      4.56 ns
            16-bit escape           3.90x  2.89x        1.00x      1.79x      4.73 ns
            21-bit escape           3.31x  2.77x        1.00x      1.61x      8.83 ns
            null                    2.87x  3.47x        1.00x      1.34x      7.76 ns
            boolean                 2.87x  3.81x        1.00x      1.08x      9.12 ns
            empty string            2.72x  2.51x        1.00x      1.09x     13.82 ns
            fixed-point float       2.30x  1.80x        1.02x      1.00x     44.66 ns
            scientific float        2.70x  2.22x        1.09x      1.00x     40.59 ns
            minimum float          10.22x  9.63x        1.01x      1.00x     46.72 ns
            <minimum float         15.40x 14.70x        1.02x      1.00x     45.64 ns
            maximum float           9.15x  8.78x        1.00x      1.02x     54.69 ns
            >maximum float          1.01x  1.00x [#b2]_ 1.01x [#b3]_ DNF    755.30 ns
            32-bit (+) integer      4.35x  2.44x        1.03x      1.00x     14.78 ns
            32-bit (-) integer      4.37x  2.52x        1.00x      1.01x     15.27 ns
            64-bit (+) integer      2.41x  1.60x        1.00x      1.01x     46.60 ns
            64-bit (-) integer      2.48x  1.62x        1.02x      1.00x     46.28 ns
            >64-bit (+) integer     1.32x  1.15x        1.00x      1.73x    114.86 ns
            >64-bit (-) integer     1.34x  1.20x        1.00x      1.38x    113.49 ns
            empty list              1.13x  1.29x        1.00x      1.07x     65.88 ns
            empty dictionary        1.15x  1.31x        1.02x      1.00x     65.14 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            32.48x 10.16x        1.00x      1.32x      0.10 ns
            inner space             7.05x  9.35x        1.00x      1.20x      0.10 ns
            7-bit character         5.27x  2.57x        1.49x      1.00x      0.35 ns
            8-bit character         2.13x  1.58x        1.00x      1.35x      1.74 ns
            11-bit character        2.60x  2.28x        1.00x      1.28x      1.53 ns
            16-bit character        2.76x  2.48x        1.16x      1.00x      1.85 ns
            21-bit character        1.92x  1.79x        1.00x      1.03x      3.78 ns
            copy 7-bit character    3.56x  1.74x        1.00x      1.47x      0.53 ns
            copy 8-bit character    2.26x  1.69x        1.00x      1.81x      1.65 ns
            copy 11-bit character   2.61x  2.30x        1.00x      1.64x      1.52 ns
            copy 16-bit character   2.36x  2.14x        1.00x      1.46x      2.16 ns
            copy 21-bit character   1.91x  1.78x        1.00x      1.38x      3.79 ns
            7-in-16-bit character   4.08x  3.36x        1.00x      1.67x      0.67 ns
            7-in-32-bit character   1.78x  1.51x        1.00x      1.06x      1.90 ns
            11-in-32-bit character  3.47x  3.18x        1.00x      1.51x      1.53 ns
            16-in-32-bit character  3.26x  2.90x        1.00x      1.54x      2.18 ns
            utf-8-sig character     3.51x  1.71x        1.00x      1.01x      0.53 ns
            utf-16le character      1.29x  1.00x        2.06x      2.05x      1.74 ns
            utf-16be character      1.25x  1.00x        1.91x      1.95x      1.94 ns
            utf-32le character      1.14x  1.00x        2.49x      2.34x      3.78 ns
            utf-32be character      1.15x  1.00x        2.60x      2.43x      3.52 ns
            double quote escape     6.08x  4.97x        1.00x      3.00x      1.23 ns
            backslash escape        6.17x  5.03x        1.00x      4.37x      1.21 ns
            character escape        5.42x  4.98x        1.00x      3.02x      1.22 ns
            7-bit escape            3.71x  3.62x        1.00x      1.68x      3.82 ns
            8-bit escape            2.90x  2.88x        1.00x      1.85x      4.83 ns
            11-bit escape           2.93x  2.89x        1.00x      1.73x      4.89 ns
            16-bit escape           2.47x  2.41x        1.00x      1.45x      5.89 ns
            21-bit escape           2.69x  2.60x        1.00x      1.63x      9.60 ns
            null                    2.33x  2.77x        1.00x      1.09x      9.47 ns
            boolean                 2.43x  2.86x        1.00x      1.18x      9.46 ns
            empty string            2.27x  2.46x        1.00x      1.11x     14.55 ns
            fixed-point float       2.33x  1.94x        1.03x      1.00x     41.27 ns
            scientific float        2.54x  2.28x        1.00x      1.01x     41.83 ns
            minimum float           9.10x  8.88x        1.00x      1.00x     45.00 ns
            <minimum float         13.22x 12.75x        1.00x      1.02x     45.46 ns
            maximum float           8.63x  8.12x        1.00x      1.08x     51.61 ns
            >maximum float          1.01x  1.00x [#c2]_ 1.01x [#c3]_ DNF    653.60 ns
            32-bit (+) integer      4.69x  2.44x        1.02x      1.00x     14.52 ns
            32-bit (-) integer      5.00x  2.52x        1.02x      1.00x     14.48 ns
            64-bit (+) integer      1.98x  1.28x        1.00x      1.09x     57.90 ns
            64-bit (-) integer      2.57x  1.69x        1.07x      1.00x     48.93 ns
            >64-bit (+) integer     1.27x  1.10x        1.00x      1.68x    123.52 ns
            >64-bit (-) integer     1.35x  1.08x        1.00x      1.39x    115.10 ns
            empty list              1.22x  1.31x        1.00x      1.02x     63.12 ns
            empty dictionary        1.14x  1.30x        1.00x      1.03x     64.79 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            29.50x  9.50x        1.00x      1.41x      0.10 ns
            inner space            11.87x  9.59x        1.00x      1.29x      0.10 ns
            7-bit character         5.15x  2.41x        1.55x      1.00x      0.35 ns
            8-bit character         2.39x  1.80x        1.00x      1.42x      1.66 ns
            11-bit character        2.61x  1.90x        1.00x      1.18x      1.64 ns
            16-bit character        3.37x  2.71x        1.21x      1.00x      1.86 ns
            21-bit character        2.03x  1.65x        1.00x      1.02x      3.79 ns
            copy 7-bit character    3.17x  1.47x        1.00x      1.38x      0.62 ns
            copy 8-bit character    2.77x  2.18x        1.00x      2.18x      1.64 ns
            copy 11-bit character   3.08x  1.98x        1.00x      1.68x      1.56 ns
            copy 16-bit character   2.85x  2.29x        1.00x      1.40x      2.21 ns
            copy 21-bit character   2.02x  1.65x        1.00x      1.41x      3.81 ns
            7-in-16-bit character   5.12x  3.34x        1.00x      1.66x      0.67 ns
            7-in-32-bit character   2.24x  1.47x        1.00x      1.05x      1.92 ns
            11-in-32-bit character  3.85x  3.09x        1.00x      1.50x      1.55 ns
            16-in-32-bit character  3.53x  2.92x        1.00x      1.43x      2.34 ns
            utf-8-sig character     3.50x  1.72x        1.00x      1.02x      0.54 ns
            utf-16le character      1.67x  1.00x        2.49x      2.36x      1.78 ns
            utf-16be character      1.57x  1.00x        2.13x      2.14x      2.12 ns
            utf-32le character      1.38x  1.00x        2.39x      2.21x      3.78 ns
            utf-32be character      1.34x  1.00x        2.23x      2.08x      4.23 ns
            double quote escape     5.08x  4.76x        1.00x      2.85x      1.21 ns
            backslash escape        5.12x  4.71x        1.00x      2.84x      1.21 ns
            character escape        5.75x  4.72x        1.00x      4.45x      1.21 ns
            7-bit escape            2.87x  3.42x        1.00x      1.67x      3.83 ns
            8-bit escape            2.27x  2.73x        1.00x      1.84x      4.84 ns
            11-bit escape           2.38x  2.85x        1.00x      1.81x      4.76 ns
            16-bit escape           1.89x  2.30x        1.00x      1.46x      5.99 ns
            21-bit escape           2.37x  2.51x        1.00x      1.52x      9.58 ns
            null                    2.12x  2.77x        1.00x      1.31x      9.15 ns
            boolean                 2.11x  3.03x        1.00x      1.32x      9.18 ns
            empty string            2.23x  2.64x        1.00x      1.22x     13.46 ns
            fixed-point float       2.30x  1.80x        1.00x      1.03x     42.50 ns
            scientific float        2.64x  2.20x        1.01x      1.00x     41.40 ns
            minimum float           9.33x  8.89x        1.00x      1.05x     44.16 ns
            <minimum float         15.15x 13.12x        1.00x      1.06x     44.33 ns
            maximum float           8.62x  8.15x        1.00x      1.05x     51.67 ns
            >maximum float          1.02x  1.00x [#d2]_ 1.04x [#d3]_ DNF    655.63 ns
            32-bit (+) integer      4.53x  2.43x        1.09x      1.00x     14.94 ns
            32-bit (-) integer      5.25x  2.92x        1.07x      1.00x     13.84 ns
            64-bit (+) integer      2.35x  1.54x        1.02x      1.00x     46.67 ns
            64-bit (-) integer      2.42x  1.57x        1.02x      1.00x     47.15 ns
            >64-bit (+) integer     1.37x  1.08x        1.00x      1.73x    112.73 ns
            >64-bit (-) integer     1.36x  1.09x        1.00x      1.37x    111.72 ns
            empty list              1.21x  1.39x        1.03x      1.00x     61.87 ns
            empty dictionary        1.22x  1.35x        1.00x      1.01x     63.42 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            36.78x  9.54x        1.00x      1.30x      0.10 ns
            inner space             7.01x  9.50x        1.00x      1.29x      0.10 ns
            7-bit character         5.16x  2.44x        1.77x      1.00x      0.35 ns
            8-bit character         2.08x  1.51x        1.00x      1.27x      1.66 ns
            11-bit character        2.71x  2.09x        1.00x      1.10x      1.55 ns
            16-bit character        2.88x  2.37x        1.19x      1.00x      1.84 ns
            21-bit character        2.19x  1.85x        1.13x      1.00x      3.40 ns
            copy 7-bit character    3.28x  1.56x        1.00x      1.49x      0.55 ns
            copy 8-bit character    2.06x  1.50x        1.00x      1.89x      1.69 ns
            copy 11-bit character   2.76x  2.11x        1.00x      1.55x      1.54 ns
            copy 16-bit character   2.43x  1.98x        1.00x      1.37x      2.20 ns
            copy 21-bit character   1.94x  1.64x        1.00x      1.25x      3.82 ns
            7-in-16-bit character   4.66x  3.25x        1.00x      1.63x      0.68 ns
            7-in-32-bit character   2.07x  1.52x        1.00x      1.13x      1.92 ns
            11-in-32-bit character  3.71x  2.95x        1.00x      2.08x      1.55 ns
            16-in-32-bit character  3.01x  2.62x        1.00x      1.36x      2.46 ns
            utf-8-sig character     3.45x  1.70x        1.00x      1.01x      0.55 ns
            utf-16le character      1.52x  1.00x        2.08x      2.00x      1.83 ns
            utf-16be character      1.45x  1.00x        1.97x      1.89x      2.06 ns
            utf-32le character      1.24x  1.00x        2.13x      1.86x      4.83 ns
            utf-32be character      1.24x  1.00x        2.11x      1.88x      4.93 ns
            double quote escape     3.66x  3.71x        1.00x      2.02x      1.64 ns
            backslash escape        3.82x  3.86x        1.00x      2.07x      1.58 ns
            character escape        3.72x  4.00x        1.00x      2.07x      1.59 ns
            7-bit escape            3.96x  3.84x        1.00x      1.61x      3.59 ns
            8-bit escape            3.10x  2.96x        1.00x      1.88x      4.59 ns
            11-bit escape           2.92x  2.75x        1.00x      1.49x      5.30 ns
            16-bit escape           3.02x  2.80x        1.00x      1.66x      5.18 ns
            21-bit escape           2.59x  2.42x        1.00x      1.42x     10.37 ns
            null                    2.33x  2.88x        1.00x      1.32x      9.19 ns
            boolean                 2.39x  2.96x        1.00x      1.38x      9.29 ns
            empty string            2.41x  2.72x        1.00x      1.38x     13.17 ns
            fixed-point float       2.46x  2.08x        1.06x      1.00x     37.15 ns
            scientific float        2.76x  2.35x        1.03x      1.00x     36.81 ns
            minimum float          10.53x 10.11x        1.00x      1.03x     41.56 ns
            <minimum float         16.13x 15.77x        1.00x      1.00x     40.57 ns
            maximum float           9.49x  9.05x        1.00x      1.01x     48.50 ns
            >maximum float          1.03x  1.00x [#e2]_ 1.04x [#e3]_ DNF    711.63 ns
            32-bit (+) integer      3.94x  2.24x        1.09x      1.00x     16.40 ns
            32-bit (-) integer      4.96x  2.89x        1.33x      1.00x     13.37 ns
            64-bit (+) integer      2.50x  1.55x        1.00x      1.01x     44.82 ns
            64-bit (-) integer      2.62x  1.63x        1.04x      1.00x     43.22 ns
            >64-bit (+) integer     1.29x  1.11x        1.00x      1.62x    121.27 ns
            >64-bit (-) integer     1.30x  1.10x        1.00x      1.30x    121.47 ns
            empty list              1.26x  1.40x        1.00x      1.03x     54.94 ns
            empty dictionary        1.23x  1.37x        1.00x      1.03x     56.23 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            44.16x  8.49x        1.00x      1.29x      0.10 ns
            inner space            14.49x  8.63x        1.00x      1.31x      0.10 ns
            7-bit character         4.47x  2.48x        1.64x      1.00x      0.36 ns
            8-bit character         2.27x  1.89x        1.00x      1.51x      1.60 ns
            11-bit character        2.51x  2.13x        1.00x      1.08x      1.68 ns
            16-bit character        2.91x  2.50x        1.20x      1.00x      1.83 ns
            21-bit character        1.85x  1.66x        1.00x      1.01x      3.78 ns
            copy 7-bit character    2.94x  1.60x        1.00x      1.90x      0.54 ns
            copy 8-bit character    1.95x  1.53x        1.00x      1.86x      1.66 ns
            copy 11-bit character   2.60x  2.13x        1.00x      1.70x      1.52 ns
            copy 16-bit character   2.54x  2.20x        1.00x      1.46x      2.11 ns
            copy 21-bit character   1.75x  1.56x        1.00x      1.37x      4.02 ns
            7-in-16-bit character   4.34x  3.26x        1.00x      1.66x      0.67 ns
            7-in-32-bit character   1.84x  1.45x        1.00x      1.04x      1.93 ns
            11-in-32-bit character  3.25x  2.95x        1.00x      1.57x      1.64 ns
            16-in-32-bit character  3.18x  2.87x        1.00x      1.50x      2.20 ns
            utf-8-sig character     3.07x  1.74x        1.00x      1.00x      0.54 ns
            utf-16le character      1.45x  1.00x        2.19x      2.10x      1.74 ns
            utf-16be character      1.36x  1.00x        2.00x      1.95x      2.01 ns
            utf-32le character      1.17x  1.00x        2.16x      2.02x      4.72 ns
            utf-32be character      1.15x  1.00x        2.22x      2.00x      4.77 ns
            double quote escape     5.02x  3.38x        1.00x      1.85x      1.56 ns
            backslash escape        4.95x  3.38x        1.00x      1.84x      1.58 ns
            character escape        4.96x  3.38x        1.00x      1.84x      1.57 ns
            7-bit escape            4.20x  3.46x        1.00x      1.51x      3.58 ns
            8-bit escape            3.23x  2.71x        1.00x      1.77x      4.60 ns
            11-bit escape           2.95x  2.46x        1.00x      1.42x      5.26 ns
            16-bit escape           2.97x  2.54x        1.00x      1.58x      5.17 ns
            21-bit escape           2.52x  2.24x        1.00x      1.40x     10.31 ns
            null                    2.07x  2.52x        1.00x      1.30x      9.18 ns
            boolean                 2.18x  2.74x        1.00x      1.30x      9.32 ns
            empty string            2.34x  2.90x        1.00x      1.32x     13.16 ns
            fixed-point float       2.33x  1.98x        1.05x      1.00x     36.90 ns
            scientific float        2.59x  2.20x        1.03x      1.00x     36.74 ns
            minimum float           9.28x  8.94x        1.00x      1.02x     41.02 ns
            <minimum float         13.73x 13.22x        1.00x      1.03x     40.95 ns
            maximum float           8.35x  7.42x        1.00x      1.01x     48.71 ns
            >maximum float          1.07x  1.00x [#f2]_ 1.07x [#f3]_ DNF    596.04 ns
            32-bit (+) integer      4.47x  2.26x        1.12x      1.00x     14.10 ns
            32-bit (-) integer      5.16x  2.64x        1.29x      1.00x     12.34 ns
            64-bit (+) integer      2.46x  1.57x        1.01x      1.00x     43.08 ns
            64-bit (-) integer      2.65x  1.63x        1.09x      1.00x     40.63 ns
            >64-bit (+) integer     1.34x  1.12x        1.00x      1.69x    118.31 ns
            >64-bit (-) integer     1.27x  1.12x        1.00x      1.30x    118.94 ns
            empty list              1.28x  1.36x        1.01x      1.00x     54.99 ns
            empty dictionary        1.22x  1.46x        1.01x      1.00x     53.56 ns
            ====================== ====== ====== ============ ========== ============

.. warning:: The Python version of :mod:`jsonyx` is up to 58.31x slower for
    encoding, 190.70x for incremental encoding and 87.76x for decoding, so make
    sure you have a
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