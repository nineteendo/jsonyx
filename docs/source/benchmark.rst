Benchmark (Dec 13, 2026)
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

        ====================== ======= ====== ============ ===== ============
        case                      json jsonyx fastsimdjson rjson fastest time
        ====================== ======= ====== ============ ===== ============
        7-bit character         22.14x  6.38x        2.86x 1.00x      0.17 ns
        8-bit character          7.01x  2.91x        1.00x 2.33x      0.59 ns
        11-bit character         4.14x  1.74x        1.08x 1.00x      1.37 ns
        16-bit character         3.72x  1.69x        1.00x 1.51x      1.60 ns
        21-bit character         2.49x  1.36x        1.39x 1.00x      3.02 ns
        copy 7-bit character    22.20x 15.23x        2.87x 1.00x      0.17 ns
        copy 8-bit character     3.22x  2.71x        1.51x 1.00x      1.41 ns
        copy 11-bit character    4.12x  3.20x        3.41x 1.00x      1.38 ns
        copy 16-bit character    2.44x  1.92x        1.63x 1.00x      2.44 ns
        copy 21-bit character    3.08x  2.42x        4.42x 1.00x      2.47 ns
        7-in-16-bit character   12.89x  4.61x        2.95x 1.00x      0.44 ns
        7-in-32-bit character   13.82x  5.82x        1.49x 1.00x      0.47 ns
        11-in-32-bit character   4.31x  2.00x        1.00x 1.17x      1.51 ns
        16-in-32-bit character   3.96x  2.38x        1.00x 1.92x      1.95 ns
        double quote escape      1.83x  1.44x        1.18x 1.00x      1.76 ns
        backslash escape         1.66x  1.37x        1.17x 1.00x      1.76 ns
        character escape         1.87x  1.38x        1.15x 1.00x      1.81 ns
        7-bit escape             3.07x  2.89x        1.00x 1.16x      1.80 ns
        null                     5.24x  5.41x        1.04x 1.00x      4.81 ns
        boolean                  5.52x  5.33x        1.26x 1.00x      4.89 ns
        empty string             4.89x  5.37x        1.31x 1.00x      5.43 ns
        zero float              22.60x  7.38x        2.14x 1.00x      4.29 ns
        fixed-point float        5.57x  2.07x        1.10x 1.00x     20.76 ns
        scientific float        14.73x  2.13x        1.60x 1.00x     20.82 ns
        minimum float           22.53x  2.17x        1.15x 1.00x     24.05 ns
        maximum float          101.82x  2.75x        1.55x 1.00x     19.21 ns
        zero integer            10.80x  9.40x        2.20x 1.00x      2.92 ns
        32-bit (+) integer       7.00x  4.36x        1.36x 1.00x      8.94 ns
        32-bit (-) integer       6.60x  4.57x        1.36x 1.00x      9.19 ns
        64-bit (+) integer       5.48x  3.02x        1.41x 1.00x     16.49 ns
        64-bit (-) integer       4.94x  2.88x        1.50x 1.00x     16.59 ns
        >64-bit (+) integer      1.00x  1.11x   [#a1]_ DNF 2.89x     89.81 ns
        >64-bit (-) integer      1.00x  1.14x   [#a1]_ DNF 1.28x     91.17 ns
        empty list               4.54x  5.37x        1.05x 1.00x      6.80 ns
        non-empty list           9.94x  3.82x        1.08x 1.00x     13.93 ns
        empty dictionary         4.74x  6.29x        1.00x 1.19x      7.30 ns
        non-empty dictionary     9.62x  3.99x        1.28x 1.00x     21.43 ns
        ====================== ======= ====== ============ ===== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         21.79x  7.50x        2.70x 1.00x      0.18 ns
            8-bit character          7.31x  4.05x        1.00x 2.24x      0.57 ns
            11-bit character         3.39x  1.89x        1.00x 1.21x      1.52 ns
            16-bit character         3.93x  2.47x        1.00x 1.97x      1.59 ns
            21-bit character         2.56x  1.23x        1.18x 1.00x      3.00 ns
            copy 7-bit character    22.01x 16.27x        2.77x 1.00x      0.18 ns
            copy 8-bit character     3.13x  2.84x        1.57x 1.00x      1.34 ns
            copy 11-bit character    2.80x  2.31x        1.56x 1.00x      1.86 ns
            copy 16-bit character    1.97x  1.68x        1.27x 1.00x      3.13 ns
            copy 21-bit character    3.28x  2.39x        2.83x 1.00x      2.35 ns
            7-in-16-bit character   10.62x  4.34x        2.57x 1.00x      0.50 ns
            7-in-32-bit character   15.75x  6.09x        1.60x 1.00x      0.44 ns
            11-in-32-bit character   5.08x  1.96x        1.28x 1.00x      1.31 ns
            16-in-32-bit character   3.79x  1.72x        1.00x 1.64x      1.97 ns
            double quote escape      2.35x  1.78x        1.57x 1.00x      1.52 ns
            backslash escape         2.23x  1.60x        1.37x 1.00x      1.52 ns
            character escape         2.37x  1.75x        1.36x 1.00x      1.53 ns
            7-bit escape             3.33x  3.01x        1.00x 1.01x      1.80 ns
            null                     4.37x  4.82x        1.04x 1.00x      5.21 ns
            boolean                  5.89x  4.11x        1.09x 1.00x      6.42 ns
            empty string            13.75x  6.36x        1.47x 1.00x      4.73 ns
            zero float              23.39x  7.56x        2.60x 1.00x      4.01 ns
            fixed-point float        5.93x  2.34x        1.20x 1.00x     18.81 ns
            scientific float        15.27x  2.09x        1.59x 1.00x     20.68 ns
            minimum float           25.16x  2.17x        1.16x 1.00x     24.10 ns
            maximum float          111.65x  3.42x        1.67x 1.00x     17.96 ns
            zero integer             9.66x  7.99x        1.69x 1.00x      3.43 ns
            32-bit (+) integer       7.18x  3.91x        1.30x 1.00x      9.32 ns
            32-bit (-) integer       7.13x  4.07x        1.30x 1.00x      9.49 ns
            64-bit (+) integer       5.40x  2.97x        1.55x 1.00x     17.32 ns
            64-bit (-) integer       4.99x  2.85x        1.56x 1.00x     17.60 ns
            >64-bit (+) integer      1.00x  1.13x   [#b1]_ DNF 2.86x     96.04 ns
            >64-bit (-) integer      1.00x  1.12x   [#b1]_ DNF 1.22x    101.61 ns
            empty list               4.29x  5.02x        1.04x 1.00x      7.30 ns
            non-empty list          11.43x  4.21x        1.09x 1.00x     12.63 ns
            empty dictionary         4.54x  5.79x        1.15x 1.00x      6.58 ns
            non-empty dictionary    10.30x  4.22x        1.26x 1.00x     21.16 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         23.38x  6.21x        2.86x 1.00x      0.18 ns
            8-bit character          9.11x  4.38x        1.00x 3.57x      0.55 ns
            11-bit character         4.54x  1.91x        1.23x 1.00x      1.25 ns
            16-bit character         4.14x  2.11x        1.00x 1.35x      1.61 ns
            21-bit character         3.41x  1.96x        1.73x 1.00x      2.40 ns
            copy 7-bit character    23.04x 13.30x        2.80x 1.00x      0.18 ns
            copy 8-bit character     2.59x  1.99x        1.06x 1.00x      1.96 ns
            copy 11-bit character    4.49x  2.96x        2.29x 1.00x      1.26 ns
            copy 16-bit character    3.04x  2.18x        1.82x 1.00x      2.18 ns
            copy 21-bit character    3.49x  2.95x        3.09x 1.00x      2.36 ns
            7-in-16-bit character   14.56x  5.75x        3.34x 1.00x      0.39 ns
            7-in-32-bit character   15.39x  6.82x        1.56x 1.00x      0.44 ns
            11-in-32-bit character   5.28x  2.31x        1.25x 1.00x      1.18 ns
            16-in-32-bit character   4.17x  2.37x        1.00x 1.67x      1.96 ns
            double quote escape      1.82x  1.31x        1.00x 1.16x      2.06 ns
            backslash escape         1.88x  1.15x        1.00x 1.14x      2.07 ns
            character escape         1.87x  1.18x        1.00x 1.14x      2.07 ns
            7-bit escape             3.26x  2.66x        1.00x 1.49x      1.77 ns
            null                     5.50x  5.80x        1.14x 1.00x      4.33 ns
            boolean                  6.61x  6.20x        1.57x 1.00x      4.00 ns
            empty string            11.33x  6.08x        1.48x 1.00x      4.78 ns
            zero float              23.95x  8.40x        2.98x 1.00x      3.79 ns
            fixed-point float        5.64x  2.41x        1.24x 1.00x     18.57 ns
            scientific float        14.60x  2.13x        1.67x 1.00x     20.70 ns
            minimum float           21.73x  2.13x        1.13x 1.00x     24.83 ns
            maximum float          124.00x  3.52x        1.75x 1.00x     17.55 ns
            zero integer            16.92x  7.31x        1.72x 1.00x      3.64 ns
            32-bit (+) integer       8.77x  3.86x        1.36x 1.00x      9.30 ns
            32-bit (-) integer       9.38x  3.93x        1.35x 1.00x      9.32 ns
            64-bit (+) integer       5.83x  3.08x        1.46x 1.00x     17.46 ns
            64-bit (-) integer       5.84x  3.12x        1.47x 1.00x     17.57 ns
            >64-bit (+) integer      1.00x  1.13x   [#c1]_ DNF 2.24x    110.70 ns
            >64-bit (-) integer      1.10x  1.29x   [#c1]_ DNF 1.00x    100.99 ns
            empty list               4.62x  5.47x        1.09x 1.00x      7.04 ns
            non-empty list          10.98x  4.16x        1.13x 1.00x     12.96 ns
            empty dictionary         4.92x  6.35x        1.12x 1.00x      6.34 ns
            non-empty dictionary    12.41x  5.58x        1.44x 1.00x     16.31 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         12.97x  6.19x        3.06x 1.00x      0.18 ns
            8-bit character          5.31x  3.32x        1.00x 2.51x      0.59 ns
            11-bit character         3.63x  1.88x        1.00x 1.15x      1.60 ns
            16-bit character         3.53x  1.81x        1.00x 1.80x      1.62 ns
            21-bit character         3.07x  1.74x        1.51x 1.00x      2.44 ns
            copy 7-bit character    14.15x 12.27x        2.61x 1.00x      0.21 ns
            copy 8-bit character     2.59x  2.59x        1.43x 1.00x      1.47 ns
            copy 11-bit character    3.16x  2.37x        1.58x 1.00x      1.84 ns
            copy 16-bit character    1.77x  1.33x        1.23x 1.00x      3.23 ns
            copy 21-bit character    3.05x  2.74x        2.80x 1.00x      2.37 ns
            7-in-16-bit character    9.30x  4.46x        2.58x 1.00x      0.50 ns
            7-in-32-bit character   13.40x  6.78x        1.55x 1.00x      0.45 ns
            11-in-32-bit character   5.14x  2.60x        1.24x 1.00x      1.31 ns
            16-in-32-bit character   3.69x  2.02x        1.00x 1.65x      1.96 ns
            double quote escape      1.19x  1.30x        1.00x 1.15x      2.08 ns
            backslash escape         1.42x  1.16x        1.00x 1.14x      2.08 ns
            character escape         1.51x  1.17x        1.00x 1.14x      2.07 ns
            7-bit escape             2.42x  2.64x        1.00x 1.48x      1.79 ns
            null                     5.27x  5.83x        1.16x 1.00x      3.87 ns
            boolean                  4.36x  4.77x        1.18x 1.00x      4.87 ns
            empty string            11.18x  6.24x        1.42x 1.00x      4.48 ns
            zero float              24.64x  8.41x        2.96x 1.00x      3.55 ns
            fixed-point float        5.67x  2.42x        1.23x 1.00x     18.79 ns
            scientific float        14.93x  2.18x        1.72x 1.00x     20.46 ns
            minimum float           22.61x  2.23x        1.19x 1.00x     23.86 ns
            maximum float          117.03x  3.62x        1.70x 1.00x     17.66 ns
            zero integer            21.08x  8.41x        2.03x 1.00x      3.15 ns
            32-bit (+) integer       9.35x  3.63x        1.28x 1.00x      9.28 ns
            32-bit (-) integer       8.32x  3.83x        1.20x 1.00x     10.30 ns
            64-bit (+) integer       6.59x  2.71x        1.37x 1.00x     17.26 ns
            64-bit (-) integer       5.69x  2.60x        1.25x 1.00x     19.91 ns
            >64-bit (+) integer      1.00x  1.18x   [#d1]_ DNF 2.09x    121.48 ns
            >64-bit (-) integer      1.06x  1.26x   [#d1]_ DNF 1.00x    109.97 ns
            empty list               4.13x  4.97x        1.07x 1.00x      7.30 ns
            non-empty list          10.00x  3.95x        1.24x 1.00x     12.76 ns
            empty dictionary         5.10x  6.12x        1.11x 1.00x      6.75 ns
            non-empty dictionary    10.78x  4.75x        1.08x 1.00x     19.88 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         25.69x  6.11x        2.63x 1.00x      0.18 ns
            8-bit character          8.35x  3.33x        1.00x 2.64x      0.61 ns
            11-bit character         4.69x  2.46x        1.13x 1.00x      1.25 ns
            16-bit character         4.26x  2.47x        1.00x 1.25x      1.56 ns
            21-bit character         2.68x  1.48x        1.16x 1.00x      3.05 ns
            copy 7-bit character    25.51x 14.93x        2.63x 1.00x      0.18 ns
            copy 8-bit character     3.24x  2.24x        1.30x 1.00x      1.60 ns
            copy 11-bit character    4.69x  3.90x        2.23x 1.00x      1.26 ns
            copy 16-bit character    3.44x  2.93x        2.01x 1.00x      1.95 ns
            copy 21-bit character    3.34x  2.71x        2.69x 1.00x      2.46 ns
            7-in-16-bit character   10.97x  4.51x        2.50x 1.00x      0.51 ns
            7-in-32-bit character   12.41x  5.09x        1.29x 1.00x      0.55 ns
            11-in-32-bit character   4.73x  2.34x        1.00x 1.07x      1.55 ns
            16-in-32-bit character   3.71x  1.92x        1.00x 1.46x      2.05 ns
            double quote escape      1.66x  1.32x        1.00x 1.19x      2.05 ns
            backslash escape         1.79x  1.26x        1.00x 1.18x      2.05 ns
            character escape         1.45x  1.33x        1.00x 1.16x      2.04 ns
            7-bit escape             3.41x  2.92x        1.00x 1.50x      1.77 ns
            null                    11.28x  5.69x        1.10x 1.00x      4.10 ns
            boolean                 11.06x  5.25x        1.28x 1.00x      4.39 ns
            empty string            17.88x  6.15x        1.61x 1.00x      4.62 ns
            zero float              25.81x  6.68x        2.36x 1.00x      4.26 ns
            fixed-point float        6.95x  2.39x        1.25x 1.00x     18.59 ns
            scientific float        14.53x  2.15x        1.63x 1.00x     20.55 ns
            minimum float           24.70x  2.26x        1.23x 1.00x     23.87 ns
            maximum float          113.41x  3.35x        1.69x 1.00x     17.55 ns
            zero integer            30.19x  7.41x        3.09x 1.00x      3.13 ns
            32-bit (+) integer      11.59x  3.89x        1.86x 1.00x      9.28 ns
            32-bit (-) integer      12.15x  3.72x        1.82x 1.00x      9.48 ns
            64-bit (+) integer       7.75x  2.82x        1.45x 1.00x     17.44 ns
            64-bit (-) integer       7.81x  2.67x        1.48x 1.00x     17.43 ns
            >64-bit (+) integer      1.13x  1.00x   [#e1]_ DNF 1.32x    125.60 ns
            >64-bit (-) integer      1.35x  1.33x   [#e1]_ DNF 1.00x    101.66 ns
            empty list               7.31x  4.67x        1.04x 1.00x      7.30 ns
            non-empty list          14.67x  4.48x        1.00x 1.11x     11.51 ns
            empty dictionary         7.72x  5.46x        1.01x 1.00x      6.82 ns
            non-empty dictionary    19.82x  5.12x        1.44x 1.00x     16.63 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         23.89x  6.15x        2.83x 1.00x      0.18 ns
            8-bit character          8.72x  3.09x        1.00x 2.44x      0.61 ns
            11-bit character         3.23x  1.78x        1.00x 1.05x      1.52 ns
            16-bit character         3.38x  2.07x        1.00x 1.28x      1.70 ns
            21-bit character         2.07x  1.30x        1.02x 1.00x      3.49 ns
            copy 7-bit character    23.54x 15.27x        2.77x 1.00x      0.18 ns
            copy 8-bit character     3.61x  2.58x        2.68x 1.00x      1.47 ns
            copy 11-bit character    3.05x  2.92x        1.76x 1.00x      1.61 ns
            copy 16-bit character    2.61x  2.51x        3.06x 1.00x      2.20 ns
            copy 21-bit character    2.53x  2.29x        2.34x 1.00x      2.85 ns
            7-in-16-bit character    8.38x  4.01x        2.40x 1.00x      0.53 ns
            7-in-32-bit character    9.38x  5.29x        1.17x 1.00x      0.60 ns
            11-in-32-bit character   3.87x  2.22x        1.00x 1.01x      1.64 ns
            16-in-32-bit character   3.25x  1.94x        1.00x 1.55x      2.05 ns
            double quote escape      1.85x  1.26x        1.00x 1.18x      2.02 ns
            backslash escape         2.34x  1.16x        1.00x 1.16x      2.02 ns
            character escape         1.99x  1.23x        1.00x 1.17x      2.02 ns
            7-bit escape             3.39x  2.93x        1.00x 1.52x      1.77 ns
            null                     9.51x  5.96x        1.00x 1.12x      4.40 ns
            boolean                  8.90x  5.77x        1.14x 1.00x      4.88 ns
            empty string            15.70x  7.66x        1.38x 1.00x      4.48 ns
            zero float              29.50x  9.77x        2.57x 1.00x      3.55 ns
            fixed-point float        4.75x  2.11x        1.00x 1.14x     25.34 ns
            scientific float        19.18x  2.69x        1.66x 1.00x     23.06 ns
            minimum float           19.29x  2.49x        1.00x 1.00x     28.02 ns
            maximum float          117.30x  3.78x        1.67x 1.00x     17.94 ns
            zero integer            36.49x 11.10x        3.83x 1.00x      2.67 ns
            32-bit (+) integer      12.76x  4.36x        1.87x 1.00x      9.17 ns
            32-bit (-) integer      12.76x  4.49x        1.92x 1.00x      9.12 ns
            64-bit (+) integer       7.84x  3.14x        1.45x 1.00x     17.45 ns
            64-bit (-) integer       7.91x  3.10x        1.44x 1.00x     17.40 ns
            >64-bit (+) integer      1.09x  1.00x   [#f1]_ DNF 1.19x    132.21 ns
            >64-bit (-) integer      1.47x  1.34x   [#f1]_ DNF 1.00x     98.60 ns
            empty list               8.36x  6.46x        1.00x 1.12x      6.54 ns
            non-empty list          13.84x  5.32x        1.08x 1.00x     11.44 ns
            empty dictionary         7.84x  6.55x        1.00x 1.07x      6.38 ns
            non-empty dictionary    15.26x  5.28x        1.11x 1.00x     19.75 ns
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
        7-bit character         5.26x  1.09x        1.00x     3.00x      0.71 ns
        8-bit character         5.05x  1.00x        1.10x    10.30x      0.64 ns
        11-bit character        6.76x  1.00x        1.20x    10.87x      0.64 ns
        16-bit character        6.71x  1.00x        1.20x    15.05x      0.64 ns
        21-bit character        7.53x  1.00x        1.34x    21.93x      0.64 ns
        copy 7-bit character    2.57x  1.59x        1.00x     1.47x      1.44 ns
        copy 8-bit character    1.26x  1.00x        1.45x     2.62x      2.54 ns
        copy 11-bit character   1.64x  1.00x        1.60x     2.51x      3.23 ns
        copy 16-bit character   1.67x  1.00x        1.93x     3.27x      2.98 ns
        copy 21-bit character   1.95x  1.00x        3.22x     5.58x      2.49 ns
        7-in-16-bit character   6.20x  1.03x        1.00x     3.72x      0.77 ns
        7-in-32-bit character   6.81x  1.00x        1.08x     3.91x      0.79 ns
        11-in-32-bit character  7.69x  1.00x        1.35x    17.66x      0.64 ns
        16-in-32-bit character  7.81x  1.00x        1.20x    14.69x      0.71 ns
        double quote escape     1.58x  1.00x        1.50x     3.64x      1.79 ns
        backslash escape        1.51x  1.00x        1.57x     3.82x      1.70 ns
        character escape        1.70x  1.00x        1.53x     4.11x      1.80 ns
        7-bit escape            1.38x  1.00x        1.27x     5.02x      3.13 ns
        null                   21.69x 10.28x        1.00x     1.74x      9.44 ns
        boolean                21.19x  9.12x        1.00x     1.77x     10.65 ns
        empty string           14.22x 12.53x        1.00x     1.49x     15.52 ns
        zero float             32.97x  9.48x        1.00x     6.13x     15.37 ns
        fixed-point float      18.92x  5.82x        1.00x     4.08x     27.82 ns
        scientific float       26.48x  5.95x        1.00x    11.28x     27.10 ns
        minimum float          29.53x  5.40x        1.00x    16.66x     32.44 ns
        maximum float          84.57x  5.76x        1.00x    70.56x     28.20 ns
        zero integer           20.94x  6.94x        1.00x     3.50x     15.88 ns
        32-bit (+) integer     18.40x  7.52x        1.00x     5.18x     19.99 ns
        32-bit (-) integer     18.19x  7.42x        1.00x     5.25x     20.23 ns
        64-bit (+) integer     16.06x  6.47x        1.00x     5.73x     24.30 ns
        64-bit (-) integer     14.80x  6.03x        1.00x     5.44x     26.11 ns
        >64-bit (+) integer     3.68x  1.99x        1.00x     1.40x    110.07 ns
        >64-bit (-) integer     3.67x  1.96x        1.00x     1.43x    110.96 ns
        empty list             27.08x  7.39x        1.00x     1.03x     21.62 ns
        non-empty list         35.08x  6.74x        1.00x     1.14x     31.74 ns
        empty dictionary       34.28x  7.98x        1.00x     1.47x     20.49 ns
        non-empty dictionary   31.32x  8.35x        1.00x     1.30x     50.50 ns
        ====================== ====== ====== ============ ========= ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.22x  1.38x        1.00x     3.04x      0.71 ns
            8-bit character         4.57x  1.60x        1.00x     9.65x      0.70 ns
            11-bit character        5.00x  1.49x        1.00x     9.67x      0.77 ns
            16-bit character        4.96x  1.50x        1.00x    14.89x      0.77 ns
            21-bit character        8.09x  1.00x        1.28x    20.64x      0.67 ns
            copy 7-bit character    2.59x  1.75x        1.00x     1.49x      1.43 ns
            copy 8-bit character    1.22x  1.00x        1.33x     2.62x      2.64 ns
            copy 11-bit character   1.51x  1.00x        1.81x     2.96x      2.51 ns
            copy 16-bit character   1.51x  1.00x        2.25x     4.52x      2.51 ns
            copy 21-bit character   2.08x  1.00x        2.83x     5.36x      2.60 ns
            7-in-16-bit character   5.90x  1.30x        1.00x     3.70x      0.76 ns
            7-in-32-bit character   7.26x  1.00x        1.08x     3.91x      0.79 ns
            11-in-32-bit character  8.24x  1.00x        1.28x    11.03x      0.67 ns
            16-in-32-bit character  8.24x  1.00x        1.28x    16.41x      0.67 ns
            double quote escape     1.61x  1.00x        1.38x     3.50x      1.99 ns
            backslash escape        1.75x  1.00x        1.54x     3.98x      1.75 ns
            character escape        1.67x  1.00x        1.36x     3.48x      1.98 ns
            7-bit escape            1.51x  1.00x        1.20x     4.83x      3.34 ns
            null                   18.48x  9.44x        1.00x     1.59x     10.29 ns
            boolean                19.11x  9.20x        1.00x     1.75x     10.66 ns
            empty string           12.39x 12.18x        1.00x     1.30x     16.06 ns
            zero float             28.64x  8.57x        1.00x     5.53x     16.56 ns
            fixed-point float      17.73x  5.79x        1.00x     3.93x     27.88 ns
            scientific float       25.62x  5.98x        1.00x    11.63x     27.08 ns
            minimum float          30.47x  5.25x        1.00x    18.78x     32.36 ns
            maximum float          83.95x  5.66x        1.00x    71.56x     28.67 ns
            zero integer           20.18x  6.82x        1.00x     4.24x     15.86 ns
            32-bit (+) integer     17.67x  7.09x        1.00x     5.35x     20.70 ns
            32-bit (-) integer     17.35x  7.17x        1.00x     5.43x     20.71 ns
            64-bit (+) integer     13.95x  5.71x        1.00x     5.44x     27.04 ns
            64-bit (-) integer     13.94x  5.74x        1.00x     5.52x     27.05 ns
            >64-bit (+) integer     3.11x  1.82x        1.00x     1.29x    124.09 ns
            >64-bit (-) integer     3.07x  1.81x        1.00x     1.31x    124.00 ns
            empty list             25.81x  7.12x        1.06x     1.00x     22.15 ns
            non-empty list         33.37x  6.54x        1.00x     1.10x     33.08 ns
            empty dictionary       29.61x  7.29x        1.00x     1.35x     22.29 ns
            non-empty dictionary   28.36x  8.06x        1.00x     1.24x     51.92 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.62x  1.05x        1.00x     2.67x      0.70 ns
            8-bit character         5.47x  1.00x        1.11x    10.46x      0.63 ns
            11-bit character        6.69x  1.00x        1.20x    11.07x      0.64 ns
            16-bit character        6.70x  1.00x        1.20x    19.60x      0.64 ns
            21-bit character        6.47x  1.00x        1.12x    22.58x      0.77 ns
            copy 7-bit character    2.72x  1.40x        1.00x     1.30x      1.44 ns
            copy 8-bit character    1.61x  1.00x        1.64x     3.10x      2.16 ns
            copy 11-bit character   2.13x  1.00x        2.27x     3.54x      2.00 ns
            copy 16-bit character   2.13x  1.00x        2.88x     6.25x      2.01 ns
            copy 21-bit character   1.65x  1.00x        2.71x     5.75x      3.02 ns
            7-in-16-bit character   5.93x  1.00x        1.00x     3.79x      0.76 ns
            7-in-32-bit character   6.47x  1.06x        1.00x     3.65x      0.85 ns
            11-in-32-bit character  6.60x  1.00x        1.11x     9.11x      0.77 ns
            16-in-32-bit character  6.59x  1.00x        1.11x    17.47x      0.77 ns
            double quote escape     1.70x  1.00x        1.35x     3.24x      1.98 ns
            backslash escape        2.08x  1.00x        1.58x     3.79x      1.70 ns
            character escape        2.01x  1.00x        1.53x     3.67x      1.75 ns
            7-bit escape            1.84x  1.00x        1.51x     6.32x      2.63 ns
            null                   16.80x  9.86x        1.00x     2.00x      8.98 ns
            boolean                18.00x  9.61x        1.00x     2.16x      9.27 ns
            empty string           11.18x 12.49x        1.00x     1.72x     14.28 ns
            zero float             28.41x  8.00x        1.00x     5.99x     15.08 ns
            fixed-point float      16.20x  4.95x        1.00x     3.87x     27.68 ns
            scientific float       23.59x  5.08x        1.00x    11.38x     27.01 ns
            minimum float          27.36x  4.70x        1.00x    17.14x     32.16 ns
            maximum float          89.20x  4.98x        1.00x    78.45x     27.96 ns
            zero integer           17.43x  6.67x        1.00x     4.02x     15.23 ns
            32-bit (+) integer     14.40x  6.75x        1.00x     4.88x     19.71 ns
            32-bit (-) integer     14.67x  6.94x        1.00x     5.16x     19.59 ns
            64-bit (+) integer     12.60x  6.05x        1.00x     5.47x     23.93 ns
            64-bit (-) integer     12.57x  6.03x        1.00x     5.47x     24.09 ns
            >64-bit (+) integer     3.22x  1.94x        1.00x     1.47x     96.15 ns
            >64-bit (-) integer     2.99x  1.79x        1.00x     1.49x    104.49 ns
            empty list             19.55x  6.37x        1.01x     1.00x     24.29 ns
            non-empty list         29.80x  6.49x        1.00x     1.34x     33.92 ns
            empty dictionary       25.23x  6.95x        1.00x     1.41x     21.50 ns
            non-empty dictionary   23.86x  7.48x        1.00x     1.35x     51.95 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         3.02x  1.05x        1.00x     2.51x      0.77 ns
            8-bit character         3.45x  1.00x        1.11x    11.13x      0.64 ns
            11-bit character        5.93x  1.00x        1.19x    11.71x      0.64 ns
            16-bit character        5.96x  1.00x        1.20x    19.48x      0.64 ns
            21-bit character        6.24x  1.00x        1.11x    21.22x      0.77 ns
            copy 7-bit character    1.46x  1.40x        1.00x     1.24x      1.44 ns
            copy 8-bit character    1.00x  1.09x        1.85x     3.59x      1.96 ns
            copy 11-bit character   1.89x  1.00x        3.24x     4.23x      2.01 ns
            copy 16-bit character   1.94x  1.00x        2.51x     5.39x      2.54 ns
            copy 21-bit character   1.48x  1.00x        2.39x     5.42x      3.28 ns
            7-in-16-bit character   5.06x  1.03x        1.00x     3.67x      0.76 ns
            7-in-32-bit character   5.37x  1.06x        1.00x     3.62x      0.85 ns
            11-in-32-bit character  6.26x  1.00x        1.11x     9.48x      0.77 ns
            16-in-32-bit character  6.37x  1.00x        1.11x    17.09x      0.77 ns
            double quote escape     1.06x  1.00x        1.36x     3.20x      1.98 ns
            backslash escape        1.54x  1.00x        1.60x     3.76x      1.67 ns
            character escape        1.61x  1.00x        1.54x     3.59x      1.75 ns
            7-bit escape            1.27x  1.00x        1.55x     6.14x      2.63 ns
            null                   18.02x 11.10x        1.00x     2.10x      8.51 ns
            boolean                20.42x 11.25x        1.00x     2.33x      8.40 ns
            empty string           12.43x 13.70x        1.00x     1.62x     13.73 ns
            zero float             27.97x  7.99x        1.00x     6.19x     15.46 ns
            fixed-point float      16.38x  5.10x        1.00x     4.18x     27.66 ns
            scientific float       24.02x  5.24x        1.00x    12.31x     26.98 ns
            minimum float          27.90x  4.72x        1.00x    17.91x     32.16 ns
            maximum float          87.10x  5.21x        1.00x    77.93x     27.89 ns
            zero integer           20.66x  7.52x        1.00x     5.37x     13.69 ns
            32-bit (+) integer     16.86x  7.36x        1.00x     5.75x     18.42 ns
            32-bit (-) integer     16.64x  7.51x        1.00x     6.02x     18.16 ns
            64-bit (+) integer     13.73x  6.19x        1.00x     6.12x     23.01 ns
            64-bit (-) integer     13.85x  6.22x        1.00x     6.27x     22.92 ns
            >64-bit (+) integer     3.00x  1.87x        1.00x     1.43x    107.53 ns
            >64-bit (-) integer     3.00x  1.88x        1.00x     1.45x    107.87 ns
            empty list             24.37x  7.24x        1.00x     1.03x     21.47 ns
            non-empty list         31.45x  6.91x        1.00x     1.32x     29.47 ns
            empty dictionary       28.66x  7.74x        1.00x     1.51x     19.94 ns
            non-empty dictionary   25.00x  7.23x        1.00x     1.24x     57.97 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         6.41x  1.07x        1.00x     2.61x      0.69 ns
            8-bit character         6.16x  1.00x        1.09x    10.32x      0.64 ns
            11-bit character        5.60x  1.44x        1.00x     9.19x      0.77 ns
            16-bit character        5.60x  1.44x        1.00x    15.96x      0.77 ns
            21-bit character        6.72x  1.00x        1.25x    21.51x      0.77 ns
            copy 7-bit character    3.17x  1.66x        1.00x     1.29x      1.39 ns
            copy 8-bit character    1.83x  1.00x        1.62x     3.12x      2.15 ns
            copy 11-bit character   1.46x  1.00x        1.50x     2.46x      2.94 ns
            copy 16-bit character   1.48x  1.00x        1.87x     4.16x      2.95 ns
            copy 21-bit character   1.78x  1.00x        2.56x     5.72x      2.90 ns
            7-in-16-bit character   6.70x  1.43x        1.00x     3.27x      0.77 ns
            7-in-32-bit character   6.35x  1.00x        1.06x     3.09x      0.91 ns
            11-in-32-bit character  6.82x  1.00x        1.25x    10.04x      0.77 ns
            16-in-32-bit character  6.80x  1.00x        1.38x    17.44x      0.77 ns
            double quote escape     1.51x  1.00x        1.29x     2.80x      2.42 ns
            backslash escape        1.75x  1.00x        1.43x     3.61x      1.87 ns
            character escape        1.30x  1.00x        1.34x     3.38x      2.00 ns
            7-bit escape            1.64x  1.00x        1.31x     5.30x      3.10 ns
            null                   20.59x  9.09x        1.00x     1.74x      9.41 ns
            boolean                20.91x  8.46x        1.00x     1.84x     10.23 ns
            empty string           14.06x 11.70x        1.00x     1.44x     14.72 ns
            zero float             28.71x  7.65x        1.00x     5.14x     15.54 ns
            fixed-point float      16.04x  4.61x        1.00x     3.37x     28.90 ns
            scientific float       24.39x  4.99x        1.00x    10.61x     26.50 ns
            minimum float          29.94x  4.49x        1.00x    18.29x     31.53 ns
            maximum float          84.08x  4.72x        1.00x    70.03x     28.72 ns
            zero integer           20.30x  6.25x        1.00x     3.79x     15.71 ns
            32-bit (+) integer     15.76x  6.02x        1.00x     4.41x     21.26 ns
            32-bit (-) integer     16.01x  6.14x        1.00x     4.65x     20.99 ns
            64-bit (+) integer     14.09x  5.33x        1.00x     4.95x     25.76 ns
            64-bit (-) integer     14.06x  5.34x        1.00x     5.01x     25.83 ns
            >64-bit (+) integer     3.72x  1.86x        1.00x     1.37x     99.98 ns
            >64-bit (-) integer     3.69x  1.87x        1.00x     1.39x     99.91 ns
            empty list             25.50x  6.21x        1.02x     1.00x     22.63 ns
            non-empty list         32.81x  5.87x        1.00x     1.15x     31.94 ns
            empty dictionary       27.91x  6.33x        1.00x     1.32x     22.66 ns
            non-empty dictionary   30.94x  7.31x        1.00x     1.28x     51.02 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.89x  1.08x        1.00x     2.62x      0.69 ns
            8-bit character         7.29x  1.00x        1.20x    11.65x      0.58 ns
            11-bit character        4.64x  1.00x        1.08x     9.88x      0.71 ns
            16-bit character        4.66x  1.00x        1.08x    17.54x      0.71 ns
            21-bit character        5.38x  1.00x        1.23x    21.09x      0.78 ns
            copy 7-bit character    2.89x  1.69x        1.00x     1.27x      1.42 ns
            copy 8-bit character    1.63x  1.00x        1.37x     2.59x      2.58 ns
            copy 11-bit character   1.22x  1.00x        1.69x     2.59x      2.72 ns
            copy 16-bit character   1.22x  1.00x        2.08x     4.62x      2.71 ns
            copy 21-bit character   1.50x  1.00x        2.70x     5.88x      2.82 ns
            7-in-16-bit character   4.63x  1.13x        1.00x     3.34x      0.77 ns
            7-in-32-bit character   4.44x  1.08x        1.00x     3.20x      0.96 ns
            11-in-32-bit character  5.39x  1.00x        1.22x     9.78x      0.79 ns
            16-in-32-bit character  5.38x  1.00x        1.22x    16.05x      0.79 ns
            double quote escape     1.87x  1.00x        1.48x     3.69x      1.80 ns
            backslash escape        2.74x  1.00x        1.65x     4.13x      1.61 ns
            character escape        2.06x  1.00x        1.47x     3.72x      1.79 ns
            7-bit escape            1.47x  1.00x        1.28x     5.31x      3.09 ns
            null                   27.63x 10.42x        1.00x     1.71x      9.25 ns
            boolean                27.56x  9.64x        1.00x     1.81x     10.14 ns
            empty string           18.57x 14.20x        1.00x     1.56x     14.07 ns
            zero float             38.19x  8.39x        1.00x     5.34x     15.24 ns
            fixed-point float      20.71x  5.06x        1.00x     3.34x     29.00 ns
            scientific float       29.08x  5.61x        1.00x    10.19x     26.40 ns
            minimum float          32.01x  5.00x        1.00x    16.33x     31.78 ns
            maximum float          94.83x  5.39x        1.00x    77.16x     27.47 ns
            zero integer           24.67x  6.89x        1.00x     3.85x     15.72 ns
            32-bit (+) integer     20.40x  6.96x        1.00x     4.80x     19.81 ns
            32-bit (-) integer     20.00x  6.91x        1.00x     4.83x     20.23 ns
            64-bit (+) integer     16.84x  5.86x        1.00x     5.07x     24.95 ns
            64-bit (-) integer     16.81x  5.86x        1.00x     5.14x     25.04 ns
            >64-bit (+) integer     4.28x  1.98x        1.00x     1.37x     99.82 ns
            >64-bit (-) integer     4.26x  1.96x        1.00x     1.38x    100.54 ns
            empty list             32.44x  7.06x        1.00x     1.00x     22.91 ns
            non-empty list         40.34x  6.73x        1.00x     1.13x     32.09 ns
            empty dictionary       37.52x  7.40x        1.00x     1.37x     21.99 ns
            non-empty dictionary   38.80x  8.17x        1.00x     1.26x     51.55 ns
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
        outer space            35.81x  9.70x        1.00x      1.23x      0.10 ns
        inner space             7.74x 10.24x        1.00x      1.32x      0.10 ns
        7-bit character         5.75x  4.27x        1.65x      1.00x      0.32 ns
        8-bit character         2.10x  1.81x        1.00x      1.09x      1.65 ns
        11-bit character        2.75x  2.11x        1.00x      1.06x      1.53 ns
        16-bit character        3.75x  3.07x        1.49x      1.00x      1.41 ns
        21-bit character        2.36x  1.90x        1.24x      1.00x      3.04 ns
        copy 7-bit character    3.52x  2.61x        1.00x      1.21x      0.53 ns
        copy 8-bit character    2.07x  1.79x        1.00x      1.58x      1.68 ns
        copy 11-bit character   2.78x  2.13x        1.00x      1.50x      1.51 ns
        copy 16-bit character   2.50x  2.06x        1.00x      1.19x      2.12 ns
        copy 21-bit character   1.92x  1.53x        1.00x      1.11x      3.78 ns
        7-in-16-bit character   4.85x  3.36x        1.00x      1.51x      0.67 ns
        7-in-32-bit character   1.98x  1.25x        1.00x      1.08x      1.91 ns
        11-in-32-bit character  3.63x  2.70x        1.00x      1.30x      1.54 ns
        16-in-32-bit character  3.20x  2.55x        1.00x      1.14x      2.19 ns
        utf-8-sig character     3.65x  2.72x        1.06x      1.00x      0.51 ns
        utf-16le character      1.56x  1.00x        2.00x      1.86x      1.73 ns
        utf-16be character      1.51x  1.00x        1.94x      1.78x      1.90 ns
        utf-32le character      1.46x  1.00x        2.89x      2.35x      3.06 ns
        utf-32be character      1.40x  1.00x        2.57x      2.16x      3.59 ns
        double quote escape     6.10x  4.84x        1.00x      2.39x      1.20 ns
        backslash escape        6.09x  4.92x        1.00x      2.34x      1.21 ns
        character escape        6.24x  4.87x        1.00x      2.35x      1.21 ns
        7-bit escape            4.25x  3.97x        1.00x      1.61x      3.32 ns
        8-bit escape            3.60x  3.38x        1.00x      1.97x      3.90 ns
        11-bit escape           3.26x  3.00x        1.00x      1.61x      4.56 ns
        16-bit escape           3.16x  2.91x        1.00x      1.69x      4.69 ns
        21-bit escape           2.87x  2.73x        1.00x      1.59x      8.80 ns
        null                    2.71x  3.55x        1.00x      1.18x      7.66 ns
        boolean                 2.64x  3.43x        1.00x      1.43x      8.01 ns
        empty string            2.47x  2.84x        1.00x      1.28x     12.58 ns
        zero float              2.32x  1.78x        1.00x      1.03x     43.45 ns
        fixed-point float       2.43x  1.77x        1.00x      1.03x     42.41 ns
        scientific float        2.62x  1.90x        1.00x      1.02x     42.21 ns
        minimum float           9.11x  1.99x        1.00x      1.02x     44.59 ns
        <minimum float         13.14x  1.93x        1.00x      1.05x     44.53 ns
        maximum float           8.25x  2.56x        1.00x      1.05x     52.74 ns
        >maximum float          4.86x  1.00x [#a2]_ 4.89x [#a3]_ DNF    133.40 ns
        zero integer            4.04x  2.30x        1.00x      1.05x     15.32 ns
        32-bit (+) integer      2.61x  1.71x        1.05x      1.00x     43.20 ns
        32-bit (-) integer      2.71x  1.76x        1.05x      1.00x     42.76 ns
        64-bit (+) integer      2.72x  1.61x        1.00x      1.16x     59.20 ns
        64-bit (-) integer      1.47x  1.27x        1.00x      1.46x    105.50 ns
        >64-bit (+) integer     1.43x  1.23x        1.00x      1.76x    107.78 ns
        >64-bit (-) integer     1.48x  1.24x        1.00x      1.45x    108.06 ns
        empty list              1.21x  1.34x        1.00x      1.00x     60.03 ns
        non-empty list          1.39x  1.60x        1.07x      1.00x     78.62 ns
        empty dictionary        1.21x  1.33x        1.01x      1.00x     63.39 ns
        non-empty dictionary    1.23x  1.27x        1.01x      1.00x    152.32 ns
        ====================== ====== ====== ============ ========== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            34.79x 10.23x        1.00x      1.29x      0.10 ns
            inner space            12.87x 10.46x        1.00x      1.32x      0.10 ns
            7-bit character         5.69x  4.22x        1.59x      1.00x      0.33 ns
            8-bit character         2.11x  1.81x        1.00x      1.27x      1.64 ns
            11-bit character        3.27x  2.48x        1.00x      1.11x      1.51 ns
            16-bit character        3.90x  3.19x        1.29x      1.00x      1.67 ns
            21-bit character        2.43x  1.87x        1.12x      1.00x      3.35 ns
            copy 7-bit character    3.55x  2.63x        1.00x      1.46x      0.53 ns
            copy 8-bit character    2.13x  1.83x        1.00x      1.86x      1.64 ns
            copy 11-bit character   3.25x  2.46x        1.00x      1.67x      1.51 ns
            copy 16-bit character   3.07x  2.50x        1.00x      1.42x      2.13 ns
            copy 21-bit character   2.17x  1.90x        1.00x      1.33x      3.77 ns
            7-in-16-bit character   5.11x  3.34x        1.00x      1.58x      0.68 ns
            7-in-32-bit character   2.28x  1.28x        1.00x      1.08x      1.88 ns
            11-in-32-bit character  2.86x  2.32x        1.00x      1.53x      2.26 ns
            16-in-32-bit character  4.79x  2.63x        1.00x      1.33x      2.51 ns
            utf-8-sig character     4.43x  2.62x        1.00x      1.00x      0.54 ns
            utf-16le character      1.69x  1.00x        1.99x      1.87x      1.75 ns
            utf-16be character      1.65x  1.00x        1.97x      1.87x      1.84 ns
            utf-32le character      1.48x  1.00x        2.29x      1.97x      4.00 ns
            utf-32be character      1.54x  1.00x        2.51x      2.16x      3.53 ns
            double quote escape     4.59x  3.17x        1.00x      2.52x      2.08 ns
            backslash escape        7.47x  5.96x        1.00x      1.68x      1.92 ns
            character escape        7.32x  4.61x        1.00x      2.96x      1.42 ns
            7-bit escape            5.48x  3.51x        1.00x      1.41x      4.13 ns
            8-bit escape            3.98x  3.61x        1.00x      1.77x      4.58 ns
            11-bit escape           3.78x  2.93x        1.00x      1.68x      4.73 ns
            16-bit escape           3.68x  2.95x        1.00x      1.78x      4.73 ns
            21-bit escape           3.37x  2.72x        1.00x      1.59x      8.80 ns
            null                    2.70x  3.41x        1.00x      1.36x      7.76 ns
            boolean                 2.56x  3.41x        1.00x      1.42x      8.18 ns
            empty string            2.81x  2.57x        1.00x      1.13x     13.73 ns
            zero float              2.34x  1.73x        1.02x      1.00x     43.81 ns
            fixed-point float       2.40x  1.79x        1.01x      1.00x     43.17 ns
            scientific float        2.70x  1.99x        1.09x      1.00x     39.97 ns
            minimum float          10.31x  1.90x        1.00x      1.04x     45.51 ns
            <minimum float         15.18x  1.85x        1.00x      1.03x     46.03 ns
            maximum float           9.21x  2.47x        1.02x      1.00x     53.40 ns
            >maximum float          5.74x  1.00x [#b2]_ 5.80x [#b3]_ DNF    131.98 ns
            zero integer            4.22x  2.36x        1.01x      1.00x     15.04 ns
            32-bit (+) integer      2.36x  1.66x        1.01x      1.00x     44.75 ns
            32-bit (-) integer      2.40x  1.75x        1.02x      1.00x     44.62 ns
            64-bit (+) integer      2.51x  1.62x        1.00x      1.18x     58.28 ns
            64-bit (-) integer      1.36x  1.25x        1.00x      1.42x    108.77 ns
            >64-bit (+) integer     1.33x  1.23x        1.00x      1.72x    111.24 ns
            >64-bit (-) integer     1.36x  1.23x        1.00x      1.34x    111.52 ns
            empty list              1.21x  1.29x        1.00x      1.00x     62.00 ns
            non-empty list          1.42x  1.58x        1.08x      1.00x     80.31 ns
            empty dictionary        1.17x  1.29x        1.01x      1.00x     64.11 ns
            non-empty dictionary    1.28x  1.26x        1.04x      1.00x    149.67 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            31.99x  9.97x        1.00x      1.40x      0.10 ns
            inner space             7.55x 10.02x        1.00x      1.29x      0.10 ns
            7-bit character         5.31x  2.58x        1.51x      1.00x      0.35 ns
            8-bit character         2.17x  1.62x        1.00x      1.38x      1.70 ns
            11-bit character        2.62x  2.30x        1.00x      1.28x      1.51 ns
            16-bit character        2.73x  2.46x        1.13x      1.00x      1.86 ns
            21-bit character        1.91x  1.78x        1.00x      1.03x      3.79 ns
            copy 7-bit character    3.55x  1.73x        1.00x      1.35x      0.53 ns
            copy 8-bit character    2.25x  1.68x        1.00x      1.77x      1.65 ns
            copy 11-bit character   2.61x  2.29x        1.00x      1.66x      1.52 ns
            copy 16-bit character   2.40x  2.16x        1.00x      1.36x      2.12 ns
            copy 21-bit character   1.93x  1.79x        1.00x      1.34x      3.75 ns
            7-in-16-bit character   4.11x  3.39x        1.00x      1.66x      0.67 ns
            7-in-32-bit character   1.76x  1.50x        1.00x      1.05x      1.92 ns
            11-in-32-bit character  3.50x  3.20x        1.00x      1.51x      1.53 ns
            16-in-32-bit character  3.12x  2.90x        1.00x      1.53x      2.18 ns
            utf-8-sig character     3.49x  1.70x        1.00x      1.00x      0.53 ns
            utf-16le character      1.29x  1.00x        2.01x      2.05x      1.73 ns
            utf-16be character      1.25x  1.00x        1.92x      1.94x      1.94 ns
            utf-32le character      1.14x  1.00x        2.50x      2.33x      3.77 ns
            utf-32be character      1.14x  1.00x        2.61x      2.46x      3.51 ns
            double quote escape     4.97x  4.26x        1.00x      3.27x      1.49 ns
            backslash escape        7.34x  6.11x        1.00x      3.22x      1.21 ns
            character escape        5.52x  5.46x        1.00x      3.25x      1.20 ns
            7-bit escape            3.71x  3.63x        1.00x      1.67x      3.81 ns
            8-bit escape            2.90x  2.89x        1.00x      1.85x      4.84 ns
            11-bit escape           3.00x  3.10x        1.00x      1.77x      4.73 ns
            16-bit escape           2.43x  2.52x        1.00x      1.57x      5.87 ns
            21-bit escape           2.72x  2.63x        1.00x      1.61x      9.54 ns
            null                    2.35x  2.89x        1.00x      1.03x      9.40 ns
            boolean                 2.42x  3.04x        1.00x      1.08x      9.45 ns
            empty string            2.23x  2.51x        1.00x      1.12x     14.42 ns
            zero float              2.32x  1.85x        1.05x      1.00x     40.73 ns
            fixed-point float       2.37x  1.76x        1.00x      1.04x     41.99 ns
            scientific float        2.72x  2.10x        1.11x      1.00x     38.11 ns
            minimum float           9.21x  2.00x        1.00x      1.09x     44.34 ns
            <minimum float         13.45x  1.89x        1.00x      1.01x     44.20 ns
            maximum float           8.53x  2.56x        1.00x      1.12x     51.35 ns
            >maximum float          5.15x  1.00x [#c2]_ 5.14x [#c3]_ DNF    128.56 ns
            zero integer            4.58x  2.36x        1.04x      1.00x     14.29 ns
            32-bit (+) integer      2.48x  1.81x        1.05x      1.00x     40.67 ns
            32-bit (-) integer      2.62x  1.85x        1.08x      1.00x     39.39 ns
            64-bit (+) integer      2.43x  1.59x        1.00x      1.14x     59.25 ns
            64-bit (-) integer      1.34x  1.21x        1.00x      1.36x    109.58 ns
            >64-bit (+) integer     1.34x  1.19x        1.00x      1.67x    111.83 ns
            >64-bit (-) integer     1.34x  1.22x        1.00x      1.33x    111.69 ns
            empty list              1.24x  1.31x        1.00x      1.01x     62.13 ns
            non-empty list          1.46x  1.60x        1.08x      1.00x     78.46 ns
            empty dictionary        1.15x  1.30x        1.01x      1.00x     62.90 ns
            non-empty dictionary    1.24x  1.27x        1.00x      1.08x    151.76 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            31.50x  9.18x        1.00x      1.11x      0.11 ns
            inner space            12.99x  9.61x        1.00x      1.41x      0.10 ns
            7-bit character         5.23x  2.41x        1.50x      1.00x      0.35 ns
            8-bit character         2.38x  1.81x        1.00x      1.43x      1.65 ns
            11-bit character        2.78x  2.00x        1.00x      1.27x      1.53 ns
            16-bit character        3.38x  2.73x        1.21x      1.00x      1.85 ns
            21-bit character        2.03x  1.65x        1.00x      1.02x      3.78 ns
            copy 7-bit character    3.42x  1.61x        1.00x      1.68x      0.53 ns
            copy 8-bit character    2.40x  1.82x        1.00x      1.97x      1.65 ns
            copy 11-bit character   2.79x  2.00x        1.00x      1.86x      1.53 ns
            copy 16-bit character   2.84x  2.30x        1.00x      1.32x      2.21 ns
            copy 21-bit character   2.03x  1.66x        1.00x      1.50x      3.78 ns
            7-in-16-bit character   5.11x  3.32x        1.00x      1.66x      0.67 ns
            7-in-32-bit character   2.24x  1.49x        1.00x      1.07x      1.89 ns
            11-in-32-bit character  3.85x  2.90x        1.00x      1.51x      1.54 ns
            16-in-32-bit character  3.52x  2.92x        1.00x      1.44x      2.34 ns
            utf-8-sig character     3.47x  1.71x        1.00x      1.02x      0.54 ns
            utf-16le character      1.68x  1.00x        2.36x      2.37x      1.77 ns
            utf-16be character      1.57x  1.00x        2.13x      2.14x      2.12 ns
            utf-32le character      1.37x  1.00x        2.40x      2.20x      3.79 ns
            utf-32be character      1.34x  1.00x        2.24x      2.09x      4.21 ns
            double quote escape     5.02x  4.83x        1.00x      2.82x      1.22 ns
            backslash escape        5.15x  4.97x        1.00x      2.90x      1.19 ns
            character escape        5.70x  5.12x        1.00x      2.88x      1.20 ns
            7-bit escape            2.79x  3.48x        1.00x      1.62x      3.84 ns
            8-bit escape            2.24x  2.79x        1.00x      1.83x      4.82 ns
            11-bit escape           2.38x  2.89x        1.00x      1.74x      4.86 ns
            16-bit escape           1.89x  2.34x        1.00x      1.53x      5.96 ns
            21-bit escape           2.40x  2.53x        1.00x      1.55x      9.55 ns
            null                    2.24x  2.81x        1.00x      1.29x      9.15 ns
            boolean                 2.14x  2.91x        1.00x      1.28x      9.27 ns
            empty string            2.29x  2.58x        1.00x      1.33x     13.40 ns
            zero float              2.28x  1.75x        1.00x      1.02x     42.46 ns
            fixed-point float       2.41x  1.75x        1.00x      1.00x     42.29 ns
            scientific float        2.64x  1.94x        1.00x      1.00x     41.59 ns
            minimum float           9.32x  1.93x        1.01x      1.00x     43.63 ns
            <minimum float         13.83x  1.95x        1.00x      1.04x     43.16 ns
            maximum float           8.73x  2.55x        1.00x      1.04x     50.59 ns
            >maximum float          5.21x  1.00x [#d2]_ 5.27x [#d3]_ DNF    127.74 ns
            zero integer            4.71x  2.46x        1.05x      1.00x     14.00 ns
            32-bit (+) integer      2.50x  1.78x        1.03x      1.00x     41.73 ns
            32-bit (-) integer      2.57x  1.72x        1.03x      1.00x     41.75 ns
            64-bit (+) integer      2.47x  1.60x        1.00x      1.12x     60.43 ns
            64-bit (-) integer      1.40x  1.18x        1.00x      1.41x    109.35 ns
            >64-bit (+) integer     1.41x  1.19x        1.00x      1.76x    109.14 ns
            >64-bit (-) integer     1.43x  1.20x        1.00x      1.39x    109.67 ns
            empty list              1.26x  1.38x        1.03x      1.00x     60.19 ns
            non-empty list          1.42x  1.63x        1.08x      1.00x     79.89 ns
            empty dictionary        1.21x  1.33x        1.00x      1.03x     62.09 ns
            non-empty dictionary    1.20x  1.28x        1.00x      1.01x    154.26 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            36.80x  9.51x        1.00x      1.29x      0.10 ns
            inner space             6.99x  9.44x        1.00x      1.36x      0.10 ns
            7-bit character         5.15x  2.42x        1.51x      1.00x      0.35 ns
            8-bit character         2.07x  1.64x        1.00x      1.27x      1.67 ns
            11-bit character        2.72x  2.10x        1.00x      1.12x      1.54 ns
            16-bit character        2.76x  2.26x        1.25x      1.00x      1.92 ns
            21-bit character        2.31x  1.93x        1.05x      1.00x      3.82 ns
            copy 7-bit character    3.30x  1.67x        1.00x      1.24x      0.58 ns
            copy 8-bit character    2.06x  1.50x        1.00x      1.62x      1.69 ns
            copy 11-bit character   2.71x  2.10x        1.00x      1.58x      1.54 ns
            copy 16-bit character   2.45x  2.02x        1.00x      1.40x      2.15 ns
            copy 21-bit character   1.96x  1.65x        1.00x      1.24x      3.80 ns
            7-in-16-bit character   4.62x  3.22x        1.00x      1.62x      0.68 ns
            7-in-32-bit character   2.09x  1.47x        1.00x      1.13x      1.89 ns
            11-in-32-bit character  3.74x  2.96x        1.00x      2.08x      1.55 ns
            16-in-32-bit character  3.29x  2.75x        1.00x      1.51x      2.22 ns
            utf-8-sig character     3.50x  1.72x        1.00x      1.03x      0.54 ns
            utf-16le character      1.51x  1.00x        2.08x      2.00x      1.83 ns
            utf-16be character      1.48x  1.00x        2.01x      1.90x      2.04 ns
            utf-32le character      1.25x  1.00x        2.13x      1.91x      4.80 ns
            utf-32be character      1.24x  1.00x        2.10x      1.87x      4.93 ns
            double quote escape     3.93x  3.53x        1.00x      2.13x      1.56 ns
            backslash escape        3.94x  3.50x        1.00x      2.12x      1.56 ns
            character escape        3.81x  3.63x        1.00x      2.13x      1.56 ns
            7-bit escape            3.97x  3.59x        1.00x      1.62x      3.58 ns
            8-bit escape            3.12x  2.82x        1.00x      1.85x      4.60 ns
            11-bit escape           2.98x  2.61x        1.00x      1.52x      5.29 ns
            16-bit escape           3.03x  2.69x        1.00x      1.64x      5.16 ns
            21-bit escape           2.58x  2.30x        1.00x      1.42x     10.42 ns
            null                    2.49x  2.90x        1.00x      1.09x      9.17 ns
            boolean                 2.34x  3.06x        1.00x      1.39x      9.27 ns
            empty string            1.81x  2.15x        1.00x      1.24x     18.28 ns
            zero float              2.85x  1.65x        1.00x      1.13x     45.91 ns
            fixed-point float       3.91x  1.88x        1.00x      1.03x     38.09 ns
            scientific float        2.67x  1.99x        1.04x      1.00x     36.94 ns
            minimum float          11.08x  1.98x        1.00x      1.06x     41.03 ns
            <minimum float         16.91x  1.93x        1.00x      1.14x     39.95 ns
            maximum float          10.08x  2.56x        1.01x      1.00x     47.59 ns
            >maximum float          6.19x  1.00x [#e2]_ 6.14x [#e3]_ DNF    122.37 ns
            zero integer            3.71x  2.01x        1.08x      1.00x     17.57 ns
            32-bit (+) integer      2.45x  1.95x        1.03x      1.00x     42.88 ns
            32-bit (-) integer      2.91x  1.90x        1.04x      1.00x     40.11 ns
            64-bit (+) integer      2.93x  1.62x        1.00x      1.17x     55.80 ns
            64-bit (-) integer      1.36x  1.18x        1.00x      1.28x    116.12 ns
            >64-bit (+) integer     1.28x  1.15x        1.00x      1.68x    119.85 ns
            >64-bit (-) integer     1.32x  1.19x        1.00x      1.33x    118.69 ns
            empty list              1.31x  1.41x        1.01x      1.00x     53.90 ns
            non-empty list          1.32x  1.51x        1.00x      1.00x     77.75 ns
            empty dictionary        1.25x  1.40x        1.00x      1.03x     54.75 ns
            non-empty dictionary    1.24x  1.29x        1.00x      1.09x    140.26 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            40.33x  7.75x        1.00x      1.18x      0.11 ns
            inner space            14.35x  8.53x        1.00x      1.30x      0.10 ns
            7-bit character         4.68x  2.55x        1.60x      1.00x      0.33 ns
            8-bit character         1.94x  1.51x        1.00x      1.41x      1.65 ns
            11-bit character        2.61x  2.13x        1.00x      1.19x      1.52 ns
            16-bit character        2.95x  2.55x        1.17x      1.00x      1.80 ns
            21-bit character        1.86x  1.67x        1.00x      1.03x      3.76 ns
            copy 7-bit character    2.91x  1.58x        1.00x      1.38x      0.54 ns
            copy 8-bit character    1.96x  1.53x        1.00x      1.99x      1.65 ns
            copy 11-bit character   2.59x  2.14x        1.00x      1.95x      1.52 ns
            copy 16-bit character   2.52x  2.18x        1.00x      1.78x      2.10 ns
            copy 21-bit character   1.84x  1.65x        1.00x      1.60x      3.79 ns
            7-in-16-bit character   4.29x  3.24x        1.00x      1.62x      0.68 ns
            7-in-32-bit character   1.83x  1.47x        1.00x      1.05x      1.92 ns
            11-in-32-bit character  3.47x  2.97x        1.00x      1.66x      1.54 ns
            16-in-32-bit character  3.21x  2.90x        1.00x      1.51x      2.18 ns
            utf-8-sig character     3.06x  1.73x        1.01x      1.00x      0.54 ns
            utf-16le character      1.41x  1.00x        2.14x      2.10x      1.73 ns
            utf-16be character      1.35x  1.00x        2.00x      1.96x      2.01 ns
            utf-32le character      1.16x  1.00x        2.13x      1.99x      4.72 ns
            utf-32be character      1.15x  1.00x        2.16x      2.00x      4.76 ns
            double quote escape     5.04x  3.39x        1.00x      1.89x      1.56 ns
            backslash escape        5.03x  3.38x        1.00x      1.84x      1.57 ns
            character escape        5.05x  3.39x        1.00x      1.84x      1.56 ns
            7-bit escape            4.18x  3.44x        1.00x      1.47x      3.57 ns
            8-bit escape            3.25x  2.67x        1.00x      1.78x      4.61 ns
            11-bit escape           2.94x  2.48x        1.00x      1.42x      5.26 ns
            16-bit escape           2.99x  2.54x        1.00x      1.59x      5.15 ns
            21-bit escape           2.50x  2.26x        1.00x      1.38x     10.31 ns
            null                    2.04x  2.78x        1.00x      1.30x      9.21 ns
            boolean                 2.30x  2.84x        1.00x      1.35x      9.27 ns
            empty string            2.40x  2.91x        1.00x      1.17x     13.11 ns
            zero float              2.17x  1.66x        1.00x      1.01x     39.13 ns
            fixed-point float       2.44x  1.75x        1.00x      1.03x     37.70 ns
            scientific float        2.66x  2.07x        1.10x      1.00x     35.69 ns
            minimum float           9.35x  1.87x        1.00x      1.08x     41.00 ns
            <minimum float         13.96x  1.78x        1.00x      1.03x     40.18 ns
            maximum float           8.57x  2.01x        1.00x      1.04x     47.36 ns
            >maximum float          6.67x  1.00x [#f2]_ 6.70x [#f3]_ DNF     95.24 ns
            zero integer            4.34x  2.24x        1.09x      1.00x     14.55 ns
            32-bit (+) integer      2.55x  1.69x        1.03x      1.00x     39.82 ns
            32-bit (-) integer      2.63x  1.72x        1.08x      1.00x     38.69 ns
            64-bit (+) integer      2.86x  1.45x        1.00x      1.17x     55.69 ns
            64-bit (-) integer      1.37x  1.19x        1.00x      1.39x    113.30 ns
            >64-bit (+) integer     1.34x  1.19x        1.00x      1.66x    116.88 ns
            >64-bit (-) integer     1.04x  1.00x        1.04x      1.13x    153.82 ns
            empty list              1.34x  1.49x        1.00x      1.10x     55.51 ns
            non-empty list          1.41x  1.61x        1.00x      1.03x     75.75 ns
            empty dictionary        1.21x  1.45x        1.00x      1.03x     52.66 ns
            non-empty dictionary    1.30x  1.37x        1.26x      1.00x    138.88 ns
            ====================== ====== ====== ============ ========== ============

.. warning:: The Python version of :mod:`jsonyx` is up to 57.63x slower for
    encoding, 189.80x for incremental encoding and 86.91x for decoding, so make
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