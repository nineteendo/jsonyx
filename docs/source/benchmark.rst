Benchmark (Dec 12, 2026)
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
        7-bit character         21.99x  6.32x        2.81x 1.00x      0.18 ns
        8-bit character          6.72x  2.86x        1.00x 2.30x      0.60 ns
        11-bit character         4.11x  1.74x        1.07x 1.00x      1.38 ns
        16-bit character         3.74x  1.69x        1.00x 1.53x      1.60 ns
        21-bit character         3.32x  1.80x        1.82x 1.00x      2.28 ns
        copy 7-bit character    22.06x 15.12x        2.88x 1.00x      0.17 ns
        copy 8-bit character     3.05x  2.73x        1.49x 1.00x      1.38 ns
        copy 11-bit character    4.10x  3.18x        2.08x 1.00x      1.38 ns
        copy 16-bit character    2.46x  1.94x        1.64x 1.00x      2.42 ns
        copy 21-bit character    3.21x  2.52x        3.06x 1.00x      2.37 ns
        7-in-16-bit character   12.78x  4.59x        2.91x 1.00x      0.44 ns
        7-in-32-bit character   14.22x  5.82x        1.48x 1.00x      0.47 ns
        11-in-32-bit character   4.71x  2.18x        1.07x 1.00x      1.41 ns
        16-in-32-bit character   3.75x  1.95x        1.00x 1.65x      1.95 ns
        double quote escape      1.82x  1.44x        1.18x 1.00x      1.76 ns
        backslash escape         1.64x  1.36x        1.17x 1.00x      1.77 ns
        character escape         1.91x  1.41x        1.17x 1.00x      1.76 ns
        7-bit escape             2.97x  2.92x        1.00x 1.17x      1.77 ns
        null                     5.12x  5.58x        1.03x 1.00x      4.95 ns
        boolean                  5.47x  5.74x        1.25x 1.00x      4.90 ns
        empty string             4.86x  5.65x        1.28x 1.00x      5.48 ns
        zero float              22.83x  7.35x        2.21x 1.00x      4.28 ns
        fixed-point float        5.50x  2.03x        1.10x 1.00x     20.82 ns
        scientific float        14.79x  2.11x        1.59x 1.00x     20.75 ns
        minimum float           22.19x  2.16x        1.15x 1.00x     24.39 ns
        maximum float          101.63x  3.10x        1.58x 1.00x     19.27 ns
        32-bit (+) integer      12.08x  7.48x        1.66x 1.00x      3.90 ns
        32-bit (-) integer      12.67x  8.01x        1.78x 1.00x      3.71 ns
        64-bit (+) integer       7.07x  4.45x        1.88x 1.00x      9.79 ns
        64-bit (-) integer       7.00x  4.87x        1.95x 1.00x      9.76 ns
        >64-bit (+) integer      1.00x  1.06x   [#a1]_ DNF 2.83x     91.35 ns
        >64-bit (-) integer      1.00x  1.08x   [#a1]_ DNF 1.26x     93.34 ns
        empty list               4.60x  5.27x        1.06x 1.00x      6.85 ns
        non-empty list          11.72x  4.53x        1.16x 1.00x     12.18 ns
        empty dictionary         4.04x  5.28x        1.03x 1.00x      7.07 ns
        non-empty dictionary     8.15x  4.33x        1.08x 1.00x     21.47 ns
        ====================== ======= ====== ============ ===== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         21.99x  7.50x        2.65x 1.00x      0.18 ns
            8-bit character          7.41x  3.98x        1.00x 2.44x      0.55 ns
            11-bit character         3.40x  1.89x        1.00x 1.22x      1.53 ns
            16-bit character         3.87x  2.45x        1.00x 1.97x      1.59 ns
            21-bit character         2.48x  1.21x        1.16x 1.00x      3.08 ns
            copy 7-bit character    22.19x 16.29x        2.71x 1.00x      0.17 ns
            copy 8-bit character     3.10x  2.77x        2.86x 1.00x      1.35 ns
            copy 11-bit character    2.78x  2.29x        2.52x 1.00x      1.86 ns
            copy 16-bit character    1.97x  1.68x        2.11x 1.00x      3.13 ns
            copy 21-bit character    3.33x  2.42x        4.39x 1.00x      2.32 ns
            7-in-16-bit character   10.56x  4.33x        2.57x 1.00x      0.50 ns
            7-in-32-bit character   15.68x  6.16x        1.59x 1.00x      0.44 ns
            11-in-32-bit character   5.09x  1.98x        1.27x 1.00x      1.30 ns
            16-in-32-bit character   3.83x  1.74x        1.00x 1.67x      1.94 ns
            double quote escape      2.33x  1.78x        1.34x 1.00x      1.53 ns
            backslash escape         2.19x  1.59x        1.32x 1.00x      1.56 ns
            character escape         2.29x  1.70x        1.31x 1.00x      1.57 ns
            7-bit escape             3.35x  3.03x        1.00x 1.02x      1.79 ns
            null                     4.76x  4.75x        1.01x 1.00x      5.04 ns
            boolean                  4.98x  5.02x        1.28x 1.00x      5.09 ns
            empty string            11.58x  6.17x        1.52x 1.00x      4.72 ns
            zero float              23.21x  7.69x        2.64x 1.00x      4.01 ns
            fixed-point float        6.06x  2.34x        1.23x 1.00x     18.76 ns
            scientific float        15.12x  2.21x        1.60x 1.00x     20.61 ns
            minimum float           25.07x  2.15x        1.09x 1.00x     24.15 ns
            maximum float          113.81x  2.98x        1.66x 1.00x     17.95 ns
            32-bit (+) integer      13.06x  7.82x        1.59x 1.00x      3.63 ns
            32-bit (-) integer      12.68x  7.43x        1.60x 1.00x      3.76 ns
            64-bit (+) integer       6.89x  4.12x        2.03x 1.00x     10.38 ns
            64-bit (-) integer       7.24x  4.35x        2.04x 1.00x     10.20 ns
            >64-bit (+) integer      1.00x  1.02x   [#b1]_ DNF 2.57x    105.32 ns
            >64-bit (-) integer      1.00x  1.09x   [#b1]_ DNF 1.33x     92.26 ns
            empty list               4.37x  4.96x        1.09x 1.00x      7.27 ns
            non-empty list          11.35x  4.20x        1.12x 1.00x     12.60 ns
            empty dictionary         4.50x  6.08x        1.09x 1.00x      6.58 ns
            non-empty dictionary     9.24x  3.93x        1.15x 1.00x     22.90 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         27.83x  7.36x        2.91x 1.00x      0.17 ns
            8-bit character          8.45x  4.07x        1.00x 3.29x      0.59 ns
            11-bit character         4.45x  1.89x        1.22x 1.00x      1.27 ns
            16-bit character         4.20x  2.14x        1.00x 1.37x      1.60 ns
            21-bit character         3.50x  2.03x        1.79x 1.00x      2.34 ns
            copy 7-bit character    22.92x 13.26x        2.79x 1.00x      0.18 ns
            copy 8-bit character     2.59x  1.99x        1.07x 1.00x      1.95 ns
            copy 11-bit character    4.49x  2.97x        2.26x 1.00x      1.26 ns
            copy 16-bit character    3.05x  2.18x        1.82x 1.00x      2.18 ns
            copy 21-bit character    3.51x  2.97x        3.08x 1.00x      2.35 ns
            7-in-16-bit character   14.64x  5.87x        3.38x 1.00x      0.38 ns
            7-in-32-bit character   15.36x  6.79x        1.56x 1.00x      0.45 ns
            11-in-32-bit character   5.27x  2.28x        1.25x 1.00x      1.18 ns
            16-in-32-bit character   4.19x  2.39x        1.00x 1.66x      1.94 ns
            double quote escape      1.81x  1.31x        1.00x 1.16x      2.06 ns
            backslash escape         1.88x  1.14x        1.00x 1.14x      2.07 ns
            character escape         1.87x  1.18x        1.00x 1.14x      2.07 ns
            7-bit escape             3.22x  2.62x        1.00x 1.48x      1.78 ns
            null                     5.63x  5.94x        1.13x 1.00x      4.33 ns
            boolean                  6.42x  6.57x        1.58x 1.00x      4.03 ns
            empty string            11.41x  6.06x        1.43x 1.00x      4.75 ns
            zero float              23.84x  8.45x        2.94x 1.00x      3.77 ns
            fixed-point float        5.71x  2.42x        1.26x 1.00x     18.57 ns
            scientific float        14.71x  2.16x        1.62x 1.00x     20.65 ns
            minimum float           21.86x  2.16x        1.13x 1.00x     24.77 ns
            maximum float          123.33x  3.47x        1.71x 1.00x     17.59 ns
            32-bit (+) integer      18.37x  7.64x        1.78x 1.00x      3.64 ns
            32-bit (-) integer      18.48x  7.49x        1.74x 1.00x      3.73 ns
            64-bit (+) integer       8.10x  4.18x        2.01x 1.00x     10.48 ns
            64-bit (-) integer       8.64x  4.07x        2.02x 1.00x     10.41 ns
            >64-bit (+) integer      1.00x  1.14x   [#c1]_ DNF 2.20x    113.04 ns
            >64-bit (-) integer      1.11x  1.32x   [#c1]_ DNF 1.00x    101.35 ns
            empty list               4.71x  5.52x        1.11x 1.00x      7.08 ns
            non-empty list          10.66x  4.41x        1.18x 1.00x     13.06 ns
            empty dictionary         4.85x  6.39x        1.12x 1.00x      6.32 ns
            non-empty dictionary    12.49x  5.60x        1.43x 1.00x     16.27 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         13.04x  6.20x        2.84x 1.00x      0.18 ns
            8-bit character          5.15x  3.23x        1.00x 2.44x      0.60 ns
            11-bit character         3.59x  1.88x        1.00x 1.14x      1.61 ns
            16-bit character         3.57x  1.83x        1.00x 1.80x      1.60 ns
            21-bit character         2.50x  1.41x        1.17x 1.00x      3.01 ns
            copy 7-bit character    12.93x 13.47x        2.82x 1.00x      0.18 ns
            copy 8-bit character     2.11x  2.35x        2.68x 1.00x      1.47 ns
            copy 11-bit character    3.14x  2.37x        2.57x 1.00x      1.85 ns
            copy 16-bit character    1.97x  1.48x        2.30x 1.00x      2.89 ns
            copy 21-bit character    2.44x  2.19x        3.50x 1.00x      2.95 ns
            7-in-16-bit character    9.35x  4.47x        2.59x 1.00x      0.50 ns
            7-in-32-bit character   13.49x  6.78x        1.57x 1.00x      0.44 ns
            11-in-32-bit character   5.11x  2.58x        1.22x 1.00x      1.31 ns
            16-in-32-bit character   3.73x  2.03x        1.00x 1.67x      1.95 ns
            double quote escape      1.19x  1.30x        1.00x 1.15x      2.07 ns
            backslash escape         1.42x  1.18x        1.00x 1.16x      2.07 ns
            character escape         1.54x  1.20x        1.00x 1.14x      2.07 ns
            7-bit escape             2.43x  2.63x        1.00x 1.47x      1.79 ns
            null                     5.23x  5.81x        1.12x 1.00x      3.88 ns
            boolean                  4.40x  4.82x        1.18x 1.00x      4.85 ns
            empty string            11.15x  6.24x        1.43x 1.00x      4.48 ns
            zero float              24.87x  8.34x        3.05x 1.00x      3.54 ns
            fixed-point float        5.74x  2.33x        1.24x 1.00x     18.57 ns
            scientific float        14.90x  2.24x        1.72x 1.00x     20.47 ns
            minimum float           22.76x  2.22x        1.19x 1.00x     23.80 ns
            maximum float          117.87x  3.62x        1.72x 1.00x     17.54 ns
            32-bit (+) integer      21.44x  7.44x        1.85x 1.00x      3.40 ns
            32-bit (-) integer      21.47x  7.50x        1.85x 1.00x      3.48 ns
            64-bit (+) integer       9.46x  4.31x        1.87x 1.00x     10.23 ns
            64-bit (-) integer       9.18x  4.16x        1.90x 1.00x     10.27 ns
            >64-bit (+) integer      1.00x  1.09x   [#d1]_ DNF 2.06x    123.31 ns
            >64-bit (-) integer      1.13x  1.29x   [#d1]_ DNF 1.00x    110.13 ns
            empty list               4.05x  4.98x        1.03x 1.00x      7.35 ns
            non-empty list          11.14x  4.48x        1.25x 1.00x     12.01 ns
            empty dictionary         4.48x  6.46x        1.14x 1.00x      6.09 ns
            non-empty dictionary    10.98x  4.82x        1.17x 1.00x     17.61 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         26.12x  6.21x        2.68x 1.00x      0.18 ns
            8-bit character          8.63x  3.44x        1.00x 2.68x      0.59 ns
            11-bit character         4.76x  2.48x        1.17x 1.00x      1.25 ns
            16-bit character         4.28x  2.47x        1.00x 1.24x      1.56 ns
            21-bit character         3.36x  1.85x        1.44x 1.00x      2.44 ns
            copy 7-bit character    26.06x 15.28x        2.66x 1.00x      0.18 ns
            copy 8-bit character     3.23x  2.23x        1.27x 1.00x      1.60 ns
            copy 11-bit character    4.67x  3.94x        2.30x 1.00x      1.26 ns
            copy 16-bit character    3.44x  2.94x        2.02x 1.00x      1.94 ns
            copy 21-bit character    3.27x  2.66x        2.63x 1.00x      2.50 ns
            7-in-16-bit character   11.07x  4.51x        2.50x 1.00x      0.50 ns
            7-in-32-bit character   12.50x  5.09x        1.28x 1.00x      0.55 ns
            11-in-32-bit character   4.44x  2.19x        1.05x 1.00x      1.64 ns
            16-in-32-bit character   3.74x  1.93x        1.00x 1.47x      2.03 ns
            double quote escape      1.67x  1.32x        1.00x 1.17x      2.05 ns
            backslash escape         1.78x  1.26x        1.00x 1.17x      2.04 ns
            character escape         1.43x  1.31x        1.00x 1.16x      2.04 ns
            7-bit escape             3.22x  2.74x        1.00x 1.41x      1.88 ns
            null                    11.30x  5.46x        1.09x 1.00x      4.08 ns
            boolean                 11.13x  5.15x        1.27x 1.00x      4.37 ns
            empty string            17.38x  6.44x        1.57x 1.00x      4.61 ns
            zero float              25.87x  6.38x        2.33x 1.00x      4.25 ns
            fixed-point float        7.01x  2.35x        1.29x 1.00x     18.52 ns
            scientific float        14.51x  2.08x        1.63x 1.00x     20.54 ns
            minimum float           24.71x  2.18x        1.23x 1.00x     23.78 ns
            maximum float          112.29x  3.03x        1.69x 1.00x     17.68 ns
            32-bit (+) integer      29.38x  7.71x        3.13x 1.00x      3.38 ns
            32-bit (-) integer      29.24x  7.95x        3.03x 1.00x      3.49 ns
            64-bit (+) integer      11.35x  4.02x        1.87x 1.00x     10.38 ns
            64-bit (-) integer      11.30x  4.01x        1.88x 1.00x     10.47 ns
            >64-bit (+) integer      1.09x  1.00x   [#e1]_ DNF 1.25x    130.73 ns
            >64-bit (-) integer      1.41x  1.32x   [#e1]_ DNF 1.00x    100.67 ns
            empty list               7.27x  4.69x        1.01x 1.00x      7.32 ns
            non-empty list          14.86x  4.45x        1.00x 1.12x     11.33 ns
            empty dictionary         7.68x  5.17x        1.01x 1.00x      6.80 ns
            non-empty dictionary    19.23x  5.01x        1.42x 1.00x     16.65 ns
            ====================== ======= ====== ============ ===== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ======= ====== ============ ===== ============
            case                      json jsonyx fastsimdjson rjson fastest time
            ====================== ======= ====== ============ ===== ============
            7-bit character         24.41x  6.06x        2.77x 1.00x      0.18 ns
            8-bit character          9.83x  3.48x        1.00x 2.72x      0.54 ns
            11-bit character         3.28x  1.80x        1.00x 1.06x      1.51 ns
            16-bit character         3.67x  2.24x        1.00x 1.39x      1.56 ns
            21-bit character         2.08x  1.30x        1.02x 1.00x      3.46 ns
            copy 7-bit character    24.53x 15.89x        2.88x 1.00x      0.17 ns
            copy 8-bit character     3.62x  2.59x        1.41x 1.00x      1.47 ns
            copy 11-bit character    3.04x  2.90x        1.77x 1.00x      1.61 ns
            copy 16-bit character    2.62x  2.51x        1.80x 1.00x      2.19 ns
            copy 21-bit character    2.48x  2.24x        2.27x 1.00x      2.91 ns
            7-in-16-bit character    8.43x  4.04x        2.42x 1.00x      0.53 ns
            7-in-32-bit character    9.32x  5.24x        1.15x 1.00x      0.60 ns
            11-in-32-bit character   3.90x  2.23x        1.00x 1.01x      1.63 ns
            16-in-32-bit character   3.29x  1.93x        1.00x 1.60x      2.04 ns
            double quote escape      1.85x  1.25x        1.00x 1.18x      2.02 ns
            backslash escape         2.34x  1.17x        1.00x 1.18x      2.01 ns
            character escape         2.00x  1.26x        1.00x 1.17x      2.02 ns
            7-bit escape             3.16x  2.94x        1.00x 1.51x      1.75 ns
            null                     9.64x  5.85x        1.00x 1.00x      4.33 ns
            boolean                  9.18x  5.55x        1.11x 1.00x      4.87 ns
            empty string            17.23x  7.22x        1.38x 1.00x      4.52 ns
            zero float              32.94x  9.54x        2.57x 1.00x      3.55 ns
            fixed-point float        7.00x  2.73x        1.28x 1.00x     18.62 ns
            scientific float        14.04x  2.48x        1.63x 1.00x     20.78 ns
            minimum float           22.41x  2.52x        1.15x 1.00x     23.99 ns
            maximum float          117.79x  3.53x        1.63x 1.00x     17.89 ns
            32-bit (+) integer      43.22x 12.58x        4.72x 1.00x      2.28 ns
            32-bit (-) integer      42.10x 13.21x        5.10x 1.00x      2.36 ns
            64-bit (+) integer      12.00x  4.49x        1.99x 1.00x     10.23 ns
            64-bit (-) integer      12.05x  4.50x        2.05x 1.00x     10.24 ns
            >64-bit (+) integer      1.07x  1.00x   [#f1]_ DNF 1.21x    129.37 ns
            >64-bit (-) integer      1.46x  1.35x   [#f1]_ DNF 1.00x     99.53 ns
            empty list               8.08x  6.03x        1.00x 1.11x      6.56 ns
            non-empty list          13.96x  5.04x        1.04x 1.00x     11.40 ns
            empty dictionary         8.21x  6.53x        1.00x 1.09x      6.26 ns
            non-empty dictionary    14.43x  5.06x        1.11x 1.00x     19.83 ns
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
        7-bit character         5.26x  1.09x        1.00x     3.00x      0.70 ns
        8-bit character         5.04x  1.00x        1.11x    10.19x      0.64 ns
        11-bit character        6.72x  1.00x        1.20x    10.88x      0.64 ns
        16-bit character        6.67x  1.00x        1.20x    15.08x      0.64 ns
        21-bit character        7.51x  1.00x        1.34x    22.02x      0.64 ns
        copy 7-bit character    2.62x  1.90x        1.00x     1.48x      1.44 ns
        copy 8-bit character    1.25x  1.00x        1.38x     2.54x      2.60 ns
        copy 11-bit character   1.63x  1.00x        1.70x     2.65x      2.69 ns
        copy 16-bit character   1.62x  1.00x        2.11x     3.65x      2.70 ns
        copy 21-bit character   1.97x  1.00x        3.22x     5.59x      2.49 ns
        7-in-16-bit character   6.21x  1.02x        1.00x     3.72x      0.77 ns
        7-in-32-bit character   6.74x  1.00x        1.07x     3.89x      0.79 ns
        11-in-32-bit character  7.73x  1.00x        1.34x    13.12x      0.64 ns
        16-in-32-bit character  8.13x  1.00x        1.34x    17.57x      0.64 ns
        double quote escape     1.43x  1.00x        1.38x     3.07x      2.12 ns
        backslash escape        1.51x  1.00x        1.66x     3.91x      1.77 ns
        character escape        1.79x  1.00x        1.56x     3.76x      1.81 ns
        7-bit escape            1.34x  1.00x        1.21x     4.77x      3.30 ns
        null                   21.66x 10.30x        1.00x     1.74x      9.47 ns
        boolean                20.86x  9.10x        1.00x     1.78x     10.70 ns
        empty string           14.35x 12.47x        1.00x     1.47x     15.52 ns
        zero float             32.20x  9.56x        1.00x     6.27x     15.28 ns
        fixed-point float      18.21x  5.75x        1.00x     3.97x     28.21 ns
        scientific float       24.01x  6.09x        1.00x    11.87x     29.20 ns
        minimum float          39.67x  5.72x        1.00x    16.79x     36.31 ns
        maximum float          78.66x  6.49x        1.00x    71.15x     31.08 ns
        32-bit (+) integer     23.20x  6.91x        1.00x     4.71x     15.93 ns
        32-bit (-) integer     20.64x  8.57x        1.00x     4.61x     16.97 ns
        64-bit (+) integer     17.70x  7.30x        1.00x     5.39x     21.14 ns
        64-bit (-) integer     17.86x  7.28x        1.00x     5.54x     21.10 ns
        >64-bit (+) integer     3.56x  1.92x        1.00x     1.40x    111.40 ns
        >64-bit (-) integer     3.56x  1.93x        1.00x     1.41x    112.01 ns
        empty list             27.26x  7.35x        1.00x     1.03x     21.60 ns
        non-empty list         35.88x  6.84x        1.00x     1.15x     31.48 ns
        empty dictionary       34.84x  7.90x        1.00x     1.47x     20.57 ns
        non-empty dictionary   32.84x  8.37x        1.00x     1.31x     50.49 ns
        ====================== ====== ====== ============ ========= ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         4.81x  1.43x        1.00x     3.00x      0.82 ns
            8-bit character         4.96x  1.72x        1.00x    10.56x      0.73 ns
            11-bit character        5.55x  1.67x        1.00x     9.80x      0.77 ns
            16-bit character        4.93x  1.49x        1.00x    14.81x      0.77 ns
            21-bit character        8.18x  1.00x        1.28x    20.52x      0.67 ns
            copy 7-bit character    2.59x  1.74x        1.00x     1.50x      1.42 ns
            copy 8-bit character    1.21x  1.00x        1.32x     2.68x      2.65 ns
            copy 11-bit character   1.51x  1.00x        1.82x     2.97x      2.51 ns
            copy 16-bit character   1.53x  1.00x        2.24x     4.52x      2.51 ns
            copy 21-bit character   2.08x  1.00x        2.82x     5.40x      2.59 ns
            7-in-16-bit character   5.90x  1.30x        1.00x     3.67x      0.77 ns
            7-in-32-bit character   7.26x  1.00x        1.07x     3.93x      0.80 ns
            11-in-32-bit character  8.25x  1.00x        1.28x    10.98x      0.67 ns
            16-in-32-bit character  8.22x  1.00x        1.28x    18.81x      0.67 ns
            double quote escape     1.62x  1.00x        1.36x     3.54x      1.98 ns
            backslash escape        1.75x  1.00x        1.57x     4.02x      1.75 ns
            character escape        1.66x  1.00x        1.37x     3.53x      1.98 ns
            7-bit escape            1.50x  1.00x        1.21x     5.21x      3.34 ns
            null                   17.29x 15.42x        1.00x     1.64x     11.95 ns
            boolean                17.98x  9.08x        1.00x     1.88x     12.31 ns
            empty string           14.32x 13.89x        1.00x     1.32x     15.99 ns
            zero float             29.08x  8.72x        1.00x     5.59x     16.41 ns
            fixed-point float      18.06x  5.72x        1.00x     3.88x     27.84 ns
            scientific float       26.03x  5.88x        1.00x    11.53x     27.55 ns
            minimum float          31.66x  5.36x        1.00x    18.66x     32.40 ns
            maximum float          86.45x  5.68x        1.00x    71.96x     28.58 ns
            32-bit (+) integer     21.49x  7.02x        1.00x     5.20x     15.63 ns
            32-bit (-) integer     20.03x  8.56x        1.00x     4.94x     16.73 ns
            64-bit (+) integer     15.36x  6.56x        1.00x     5.07x     23.27 ns
            64-bit (-) integer     15.11x  6.66x        1.00x     5.17x     23.55 ns
            >64-bit (+) integer     3.08x  1.82x        1.00x     1.31x    123.24 ns
            >64-bit (-) integer     3.07x  1.82x        1.00x     1.33x    123.81 ns
            empty list             26.19x  7.30x        1.07x     1.00x     21.89 ns
            non-empty list         33.86x  6.53x        1.00x     1.10x     33.05 ns
            empty dictionary       29.95x  7.34x        1.00x     1.36x     22.11 ns
            non-empty dictionary   28.51x  8.10x        1.00x     1.24x     51.89 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.62x  1.05x        1.00x     2.67x      0.71 ns
            8-bit character         5.50x  1.00x        1.11x    10.50x      0.63 ns
            11-bit character        6.68x  1.00x        1.20x    11.02x      0.64 ns
            16-bit character        6.67x  1.00x        1.20x    19.29x      0.64 ns
            21-bit character        6.53x  1.00x        1.12x    22.45x      0.77 ns
            copy 7-bit character    2.73x  1.40x        1.00x     1.30x      1.45 ns
            copy 8-bit character    1.60x  1.00x        1.64x     3.10x      2.16 ns
            copy 11-bit character   2.13x  1.00x        2.23x     3.53x      2.01 ns
            copy 16-bit character   2.13x  1.00x        2.81x     6.21x      2.01 ns
            copy 21-bit character   1.66x  1.00x        2.70x     5.74x      3.01 ns
            7-in-16-bit character   5.93x  1.00x        1.00x     4.06x      0.77 ns
            7-in-32-bit character   6.48x  1.06x        1.00x     3.91x      0.85 ns
            11-in-32-bit character  6.64x  1.00x        1.12x     9.09x      0.77 ns
            16-in-32-bit character  6.64x  1.00x        1.11x    17.36x      0.77 ns
            double quote escape     1.70x  1.00x        1.34x     3.26x      1.99 ns
            backslash escape        2.08x  1.00x        1.57x     3.83x      1.70 ns
            character escape        2.02x  1.00x        1.53x     3.71x      1.74 ns
            7-bit escape            1.83x  1.00x        1.52x     6.34x      2.62 ns
            null                   16.71x  9.84x        1.00x     1.99x      9.04 ns
            boolean                17.94x  9.54x        1.00x     2.15x      9.31 ns
            empty string           11.23x 12.48x        1.00x     1.69x     14.35 ns
            zero float             28.88x  8.31x        1.00x     6.13x     14.93 ns
            fixed-point float      16.21x  4.96x        1.00x     3.89x     27.81 ns
            scientific float       23.66x  5.13x        1.00x    11.40x     27.07 ns
            minimum float          27.52x  4.68x        1.00x    17.18x     32.08 ns
            maximum float          88.34x  5.00x        1.00x    77.91x     28.07 ns
            32-bit (+) integer     17.87x  6.61x        1.00x     4.40x     15.28 ns
            32-bit (-) integer     17.17x  7.64x        1.00x     4.48x     15.98 ns
            64-bit (+) integer     13.65x  6.68x        1.00x     4.76x     21.36 ns
            64-bit (-) integer     13.59x  6.73x        1.00x     4.99x     21.48 ns
            >64-bit (+) integer     3.19x  1.94x        1.00x     1.47x     97.42 ns
            >64-bit (-) integer     3.15x  1.93x        1.00x     1.45x     99.91 ns
            empty list             19.68x  6.49x        1.00x     1.04x     22.86 ns
            non-empty list         27.09x  6.27x        1.00x     1.31x     31.73 ns
            empty dictionary       25.28x  7.05x        1.00x     1.42x     21.36 ns
            non-empty dictionary   27.70x  7.59x        1.00x     1.36x     51.84 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         3.03x  1.04x        1.00x     2.55x      0.71 ns
            8-bit character         3.13x  1.00x        1.10x    11.06x      0.64 ns
            11-bit character        5.94x  1.00x        1.20x    11.43x      0.64 ns
            16-bit character        5.93x  1.00x        1.19x    19.38x      0.64 ns
            21-bit character        6.25x  1.00x        1.11x    21.11x      0.77 ns
            copy 7-bit character    1.46x  1.40x        1.00x     1.24x      1.44 ns
            copy 8-bit character    1.00x  1.09x        1.79x     3.55x      1.99 ns
            copy 11-bit character   1.88x  1.00x        2.30x     3.64x      2.01 ns
            copy 16-bit character   1.89x  1.00x        2.84x     6.24x      2.01 ns
            copy 21-bit character   1.49x  1.00x        2.45x     5.42x      3.01 ns
            7-in-16-bit character   4.64x  1.00x        1.00x     3.68x      0.77 ns
            7-in-32-bit character   5.39x  1.06x        1.00x     3.63x      0.85 ns
            11-in-32-bit character  6.25x  1.00x        1.11x     9.46x      0.77 ns
            16-in-32-bit character  6.31x  1.00x        1.11x    17.07x      0.77 ns
            double quote escape     1.06x  1.00x        1.38x     3.15x      1.99 ns
            backslash escape        1.57x  1.00x        1.64x     3.82x      1.64 ns
            character escape        1.62x  1.00x        1.54x     3.60x      1.74 ns
            7-bit escape            1.28x  1.00x        1.52x     6.19x      2.60 ns
            null                   18.38x 11.39x        1.00x     2.12x      8.42 ns
            boolean                20.53x 11.35x        1.00x     2.32x      8.39 ns
            empty string           12.56x 13.73x        1.00x     1.62x     13.74 ns
            zero float             27.92x  7.99x        1.00x     6.20x     15.41 ns
            fixed-point float      16.22x  5.13x        1.00x     4.12x     27.76 ns
            scientific float       23.82x  5.31x        1.00x    11.98x     27.00 ns
            minimum float          27.27x  4.71x        1.00x    17.20x     32.22 ns
            maximum float          86.34x  5.19x        1.00x    76.57x     28.04 ns
            32-bit (+) integer     21.27x  7.48x        1.00x     5.83x     13.62 ns
            32-bit (-) integer     18.05x  7.78x        1.00x     5.12x     16.02 ns
            64-bit (+) integer     15.12x  7.18x        1.00x     5.76x     20.19 ns
            64-bit (-) integer     15.07x  7.15x        1.00x     5.76x     20.28 ns
            >64-bit (+) integer     3.00x  1.87x        1.00x     1.42x    107.78 ns
            >64-bit (-) integer     3.01x  1.87x        1.00x     1.45x    107.73 ns
            empty list             22.54x  7.28x        1.00x     1.03x     21.30 ns
            non-empty list         30.40x  6.98x        1.00x     1.32x     29.57 ns
            empty dictionary       27.36x  7.73x        1.00x     1.39x     19.99 ns
            non-empty dictionary   26.20x  7.99x        1.00x     1.36x     50.17 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         6.39x  1.06x        1.00x     2.60x      0.69 ns
            8-bit character         6.23x  1.00x        1.09x    10.37x      0.63 ns
            11-bit character        5.58x  1.44x        1.00x     9.20x      0.77 ns
            16-bit character        5.59x  1.44x        1.00x    15.79x      0.77 ns
            21-bit character        6.75x  1.00x        1.25x    21.48x      0.77 ns
            copy 7-bit character    3.11x  1.64x        1.00x     1.27x      1.41 ns
            copy 8-bit character    1.83x  1.00x        1.60x     3.05x      2.15 ns
            copy 11-bit character   1.46x  1.00x        1.49x     2.40x      2.94 ns
            copy 16-bit character   1.45x  1.00x        1.86x     4.13x      2.94 ns
            copy 21-bit character   1.78x  1.00x        2.51x     5.68x      2.91 ns
            7-in-16-bit character   6.20x  1.42x        1.00x     3.27x      0.77 ns
            7-in-32-bit character   6.36x  1.00x        1.06x     3.12x      0.90 ns
            11-in-32-bit character  6.85x  1.00x        1.25x    10.02x      0.77 ns
            16-in-32-bit character  6.85x  1.00x        1.26x    16.12x      0.77 ns
            double quote escape     1.53x  1.00x        1.34x     3.36x      1.99 ns
            backslash escape        1.77x  1.00x        1.44x     3.61x      1.85 ns
            character escape        1.30x  1.00x        1.32x     3.36x      1.99 ns
            7-bit escape            1.65x  1.00x        1.31x     5.30x      3.10 ns
            null                   20.92x  9.08x        1.00x     1.75x      9.33 ns
            boolean                20.84x  8.26x        1.00x     1.82x     10.28 ns
            empty string           14.08x 11.52x        1.00x     1.45x     14.67 ns
            zero float             28.35x  7.18x        1.00x     5.33x     15.69 ns
            fixed-point float      15.83x  4.56x        1.00x     3.57x     28.97 ns
            scientific float       24.25x  4.95x        1.00x    10.64x     26.41 ns
            minimum float          29.66x  4.40x        1.00x    18.22x     31.60 ns
            maximum float          81.53x  4.57x        1.00x    68.94x     29.06 ns
            32-bit (+) integer     19.79x  5.96x        1.00x     3.94x     16.39 ns
            32-bit (-) integer     18.82x  6.89x        1.00x     3.90x     17.22 ns
            64-bit (+) integer     14.70x  5.62x        1.00x     4.35x     22.99 ns
            64-bit (-) integer     14.78x  5.67x        1.00x     4.58x     22.97 ns
            >64-bit (+) integer     3.67x  1.89x        1.00x     1.39x     98.69 ns
            >64-bit (-) integer     3.62x  1.88x        1.00x     1.41x     99.75 ns
            empty list             25.15x  6.18x        1.02x     1.00x     22.63 ns
            non-empty list         32.42x  5.83x        1.00x     1.15x     31.93 ns
            empty dictionary       27.20x  6.08x        1.00x     1.32x     22.88 ns
            non-empty dictionary   30.74x  7.04x        1.00x     1.27x     51.37 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.88x  1.08x        1.00x     2.61x      0.69 ns
            8-bit character         7.33x  1.00x        1.20x    11.64x      0.58 ns
            11-bit character        4.64x  1.00x        1.07x     9.91x      0.72 ns
            16-bit character        4.65x  1.00x        1.08x    17.45x      0.71 ns
            21-bit character        5.40x  1.00x        1.23x    21.04x      0.78 ns
            copy 7-bit character    2.86x  1.68x        1.00x     1.26x      1.43 ns
            copy 8-bit character    1.68x  1.00x        1.41x     2.68x      2.49 ns
            copy 11-bit character   1.22x  1.00x        1.67x     2.60x      2.72 ns
            copy 16-bit character   1.23x  1.00x        2.07x     4.64x      2.70 ns
            copy 21-bit character   1.48x  1.00x        2.60x     5.87x      2.82 ns
            7-in-16-bit character   4.64x  1.14x        1.00x     3.35x      0.77 ns
            7-in-32-bit character   4.41x  1.08x        1.00x     3.20x      0.96 ns
            11-in-32-bit character  5.41x  1.00x        1.22x     9.82x      0.78 ns
            16-in-32-bit character  5.41x  1.00x        1.22x    16.15x      0.78 ns
            double quote escape     1.88x  1.00x        1.48x     3.76x      1.80 ns
            backslash escape        2.79x  1.00x        1.67x     4.19x      1.61 ns
            character escape        2.05x  1.00x        1.53x     3.81x      1.79 ns
            7-bit escape            1.48x  1.00x        1.28x     5.26x      3.10 ns
            null                   27.55x 10.72x        1.00x     1.73x      9.25 ns
            boolean                27.56x  9.90x        1.00x     1.81x     10.10 ns
            empty string           19.03x 14.23x        1.00x     1.56x     13.98 ns
            zero float             39.04x  8.57x        1.00x     5.29x     15.20 ns
            fixed-point float      20.96x  5.15x        1.00x     3.33x     29.06 ns
            scientific float       29.08x  5.69x        1.00x    10.17x     26.45 ns
            minimum float          32.01x  5.06x        1.00x    16.27x     31.82 ns
            maximum float          94.84x  5.50x        1.00x    77.06x     27.52 ns
            32-bit (+) integer     25.01x  6.86x        1.00x     4.15x     15.82 ns
            32-bit (-) integer     23.92x  7.91x        1.00x     4.17x     16.56 ns
            64-bit (+) integer     18.39x  6.61x        1.00x     4.47x     22.35 ns
            64-bit (-) integer     18.25x  6.60x        1.00x     4.50x     22.55 ns
            >64-bit (+) integer     4.28x  1.97x        1.00x     1.37x     99.88 ns
            >64-bit (-) integer     4.28x  1.97x        1.00x     1.38x    100.04 ns
            empty list             32.55x  7.10x        1.01x     1.00x     22.78 ns
            non-empty list         40.34x  6.80x        1.00x     1.13x     31.94 ns
            empty dictionary       37.66x  7.43x        1.00x     1.36x     21.98 ns
            non-empty dictionary   38.29x  8.33x        1.00x     1.27x     51.31 ns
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
        outer space            34.60x  9.40x        1.00x      1.19x      0.10 ns
        inner space             7.70x 10.17x        1.00x      1.29x      0.10 ns
        7-bit character         5.81x  4.29x        1.63x      1.00x      0.32 ns
        8-bit character         2.09x  1.80x        1.00x      1.09x      1.65 ns
        11-bit character        2.74x  2.11x        1.00x      1.05x      1.53 ns
        16-bit character        3.75x  3.07x        1.49x      1.00x      1.41 ns
        21-bit character        2.37x  1.90x        1.25x      1.00x      3.02 ns
        copy 7-bit character    3.49x  2.59x        1.00x      1.17x      0.54 ns
        copy 8-bit character    2.09x  1.80x        1.00x      1.49x      1.66 ns
        copy 11-bit character   2.75x  2.12x        1.00x      1.45x      1.52 ns
        copy 16-bit character   2.51x  2.06x        1.00x      1.15x      2.11 ns
        copy 21-bit character   1.88x  1.53x        1.00x      1.11x      3.80 ns
        7-in-16-bit character   4.79x  3.37x        1.00x      1.51x      0.67 ns
        7-in-32-bit character   2.01x  1.26x        1.00x      1.10x      1.88 ns
        11-in-32-bit character  3.38x  2.58x        1.00x      1.22x      1.63 ns
        16-in-32-bit character  3.18x  2.54x        1.00x      1.14x      2.20 ns
        utf-8-sig character     3.69x  2.73x        1.05x      1.00x      0.51 ns
        utf-16le character      1.56x  1.00x        2.07x      1.86x      1.73 ns
        utf-16be character      1.50x  1.00x        1.93x      1.79x      1.89 ns
        utf-32le character      1.47x  1.00x        2.84x      2.37x      3.05 ns
        utf-32be character      1.39x  1.00x        2.56x      2.16x      3.60 ns
        double quote escape     6.03x  4.84x        1.00x      2.41x      1.21 ns
        backslash escape        6.01x  4.81x        1.00x      2.40x      1.21 ns
        character escape        6.22x  4.81x        1.00x      2.41x      1.21 ns
        7-bit escape            4.24x  3.92x        1.00x      1.59x      3.34 ns
        8-bit escape            3.59x  3.34x        1.00x      1.98x      3.92 ns
        11-bit escape           3.27x  2.95x        1.00x      1.62x      4.53 ns
        16-bit escape           3.14x  2.89x        1.00x      1.77x      4.71 ns
        21-bit escape           2.98x  2.77x        1.00x      1.60x      8.71 ns
        null                    2.78x  3.69x        1.00x      1.39x      7.58 ns
        boolean                 2.75x  3.45x        1.00x      1.34x      8.02 ns
        empty string            2.41x  2.75x        1.00x      1.33x     12.62 ns
        zero float              2.30x  1.65x        1.00x      1.01x     44.18 ns
        fixed-point float       2.42x  1.78x        1.00x      1.03x     42.32 ns
        scientific float        2.56x  1.91x        1.02x      1.00x     42.02 ns
        minimum float           9.17x  1.93x        1.00x      1.03x     44.50 ns
        <minimum float         13.04x  1.93x        1.00x      1.03x     45.33 ns
        maximum float           8.37x  2.52x        1.00x      1.03x     53.11 ns
        >maximum float          4.84x  1.00x [#a2]_ 4.85x [#a3]_ DNF    134.48 ns
        32-bit (+) integer      4.50x  2.54x        1.06x      1.00x     14.32 ns
        32-bit (-) integer      4.90x  2.69x        1.08x      1.00x     14.20 ns
        64-bit (+) integer      2.52x  2.44x        1.27x      1.00x     50.83 ns
        64-bit (-) integer      2.62x  2.06x        1.01x      1.00x     46.72 ns
        >64-bit (+) integer     1.46x  1.24x        1.00x      1.80x    107.07 ns
        >64-bit (-) integer     1.49x  1.24x        1.00x      1.41x    108.60 ns
        empty list              1.23x  1.34x        1.00x      1.00x     59.92 ns
        non-empty list          1.39x  1.64x        1.07x      1.00x     79.33 ns
        empty dictionary        1.24x  1.34x        1.02x      1.00x     63.14 ns
        non-empty dictionary    1.24x  1.25x        1.00x      1.00x    152.61 ns
        ====================== ====== ====== ============ ========== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            35.06x 10.41x        1.00x      1.31x      0.10 ns
            inner space            12.81x 10.40x        1.00x      1.31x      0.10 ns
            7-bit character         5.60x  4.17x        1.56x      1.00x      0.34 ns
            8-bit character         2.13x  1.83x        1.00x      1.29x      1.63 ns
            11-bit character        3.24x  2.45x        1.00x      1.11x      1.51 ns
            16-bit character        3.92x  3.19x        1.30x      1.00x      1.67 ns
            21-bit character        2.45x  1.87x        1.13x      1.00x      3.33 ns
            copy 7-bit character    3.56x  2.67x        1.00x      1.86x      0.53 ns
            copy 8-bit character    2.13x  1.83x        1.00x      1.86x      1.64 ns
            copy 11-bit character   3.28x  2.48x        1.00x      2.02x      1.50 ns
            copy 16-bit character   3.06x  2.50x        1.00x      1.43x      2.13 ns
            copy 21-bit character   2.11x  1.62x        1.00x      1.61x      3.83 ns
            7-in-16-bit character   5.22x  3.41x        1.00x      1.62x      0.67 ns
            7-in-32-bit character   2.27x  1.27x        1.00x      1.07x      1.90 ns
            11-in-32-bit character  4.29x  3.02x        1.00x      1.83x      1.52 ns
            16-in-32-bit character  3.75x  2.92x        1.00x      1.33x      2.24 ns
            utf-8-sig character     3.53x  2.62x        1.00x      1.01x      0.53 ns
            utf-16le character      1.69x  1.00x        1.99x      1.89x      1.74 ns
            utf-16be character      1.65x  1.00x        1.98x      1.84x      1.84 ns
            utf-32le character      1.47x  1.00x        2.29x      2.02x      3.99 ns
            utf-32be character      1.54x  1.00x        2.46x      2.15x      3.51 ns
            double quote escape     7.12x  4.94x        1.00x      2.60x      1.19 ns
            backslash escape        7.12x  4.95x        1.00x      2.57x      1.20 ns
            character escape        6.80x  4.97x        1.00x      2.61x      1.19 ns
            7-bit escape            4.92x  3.93x        1.00x      1.59x      3.35 ns
            8-bit escape            4.05x  3.30x        1.00x      1.95x      4.04 ns
            11-bit escape           3.70x  3.02x        1.00x      1.62x      4.54 ns
            16-bit escape           3.58x  2.91x        1.00x      1.64x      4.73 ns
            21-bit escape           3.31x  2.80x        1.00x      1.57x      8.74 ns
            null                    2.64x  3.51x        1.00x      1.24x      7.73 ns
            boolean                 2.72x  3.59x        1.00x      1.03x      8.19 ns
            empty string            2.73x  2.68x        1.00x      1.15x     13.69 ns
            zero float              2.27x  1.75x        1.02x      1.00x     44.26 ns
            fixed-point float       2.36x  1.72x        1.00x      1.02x     44.32 ns
            scientific float        2.65x  1.97x        1.03x      1.00x     42.46 ns
            minimum float          10.53x  1.96x        1.03x      1.00x     44.71 ns
            <minimum float         15.02x  1.92x        1.00x      1.02x     46.37 ns
            maximum float           9.00x  2.46x        1.01x      1.00x     54.54 ns
            >maximum float          5.75x  1.00x [#b2]_ 5.70x [#b3]_ DNF    135.68 ns
            32-bit (+) integer      4.33x  2.45x        1.03x      1.00x     14.93 ns
            32-bit (-) integer      4.36x  2.53x        1.00x      1.01x     15.28 ns
            64-bit (+) integer      2.42x  1.68x        1.00x      1.00x     45.92 ns
            64-bit (-) integer      2.24x  1.53x        1.00x      1.10x     50.16 ns
            >64-bit (+) integer     2.11x  1.34x        1.00x      2.01x    113.19 ns
            >64-bit (-) integer     1.31x  1.41x        1.00x      1.45x    112.04 ns
            empty list              1.22x  1.34x        1.04x      1.00x     61.53 ns
            non-empty list          1.42x  1.60x        1.08x      1.00x     81.39 ns
            empty dictionary        1.18x  1.31x        1.02x      1.00x     65.05 ns
            non-empty dictionary    1.32x  1.27x        1.04x      1.00x    151.28 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            32.39x 10.10x        1.00x      1.30x      0.10 ns
            inner space             7.60x 10.41x        1.00x      1.42x      0.10 ns
            7-bit character         5.17x  2.52x        1.57x      1.00x      0.36 ns
            8-bit character         2.42x  1.80x        1.00x      1.42x      1.82 ns
            11-bit character        2.81x  2.28x        1.00x      1.27x      1.52 ns
            16-bit character        2.74x  2.49x        1.14x      1.00x      1.85 ns
            21-bit character        1.89x  1.75x        1.00x      1.02x      3.82 ns
            copy 7-bit character    3.53x  1.73x        1.00x      1.34x      0.53 ns
            copy 8-bit character    2.26x  1.68x        1.00x      1.87x      1.65 ns
            copy 11-bit character   2.61x  2.29x        1.00x      1.68x      1.51 ns
            copy 16-bit character   2.41x  2.19x        1.00x      1.38x      2.10 ns
            copy 21-bit character   1.91x  1.79x        1.00x      1.36x      3.76 ns
            7-in-16-bit character   4.01x  3.35x        1.00x      1.62x      0.68 ns
            7-in-32-bit character   1.79x  1.51x        1.00x      1.08x      1.89 ns
            11-in-32-bit character  3.52x  3.14x        1.00x      1.51x      1.53 ns
            16-in-32-bit character  3.12x  2.86x        1.00x      1.53x      2.18 ns
            utf-8-sig character     3.42x  1.66x        1.02x      1.00x      0.55 ns
            utf-16le character      1.29x  1.00x        2.01x      2.06x      1.73 ns
            utf-16be character      1.25x  1.00x        1.90x      1.94x      1.94 ns
            utf-32le character      1.13x  1.00x        2.57x      2.33x      3.77 ns
            utf-32be character      1.14x  1.00x        2.58x      2.42x      3.53 ns
            double quote escape     6.24x  5.31x        1.00x      3.18x      1.19 ns
            backslash escape        5.64x  4.81x        1.00x      3.09x      1.33 ns
            character escape        6.78x  6.58x        1.00x      3.50x      1.23 ns
            7-bit escape            4.21x  4.07x        1.00x      1.62x      3.85 ns
            8-bit escape            2.89x  2.87x        1.00x      1.84x      4.86 ns
            11-bit escape           3.05x  3.06x        1.00x      1.82x      4.72 ns
            16-bit escape           2.46x  2.44x        1.00x      1.46x      5.89 ns
            21-bit escape           2.70x  2.58x        1.00x      1.65x      9.58 ns
            null                    2.33x  2.87x        1.00x      1.10x      9.40 ns
            boolean                 2.45x  2.88x        1.00x      1.16x      9.46 ns
            empty string            2.24x  2.42x        1.00x      1.08x     14.41 ns
            zero float              2.22x  1.70x        1.00x      1.02x     42.50 ns
            fixed-point float       2.42x  1.81x        1.05x      1.00x     40.30 ns
            scientific float        2.55x  1.87x        1.00x      1.01x     41.24 ns
            minimum float           9.47x  2.03x        1.00x      1.10x     43.25 ns
            <minimum float         13.78x  2.02x        1.00x      1.03x     43.38 ns
            maximum float           8.61x  2.56x        1.00x      1.07x     50.78 ns
            >maximum float          5.14x  1.00x [#c2]_ 5.16x [#c3]_ DNF    128.21 ns
            32-bit (+) integer      4.54x  2.51x        1.00x      1.02x     14.81 ns
            32-bit (-) integer      4.79x  2.47x        1.00x      1.00x     14.78 ns
            64-bit (+) integer      2.19x  1.39x        1.08x      1.00x     52.69 ns
            64-bit (-) integer      2.84x  1.86x        1.05x      1.00x     44.95 ns
            >64-bit (+) integer     1.32x  1.16x        1.00x      1.66x    113.42 ns
            >64-bit (-) integer     1.36x  1.20x        1.00x      1.30x    114.31 ns
            empty list              1.21x  1.33x        1.00x      1.00x     62.02 ns
            non-empty list          1.45x  1.66x        1.10x      1.00x     78.12 ns
            empty dictionary        1.21x  1.34x        1.01x      1.00x     62.92 ns
            non-empty dictionary    1.26x  1.28x        1.00x      1.07x    151.06 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            29.62x  9.56x        1.00x      1.42x      0.10 ns
            inner space            11.07x  8.77x        1.00x      1.19x      0.10 ns
            7-bit character         5.28x  2.48x        1.54x      1.00x      0.34 ns
            8-bit character         2.39x  1.81x        1.00x      1.43x      1.64 ns
            11-bit character        2.79x  2.01x        1.00x      1.27x      1.54 ns
            16-bit character        3.41x  2.75x        1.21x      1.00x      1.84 ns
            21-bit character        2.02x  1.64x        1.00x      1.02x      3.80 ns
            copy 7-bit character    3.43x  1.62x        1.00x      1.42x      0.53 ns
            copy 8-bit character    2.40x  1.82x        1.00x      2.03x      1.65 ns
            copy 11-bit character   2.77x  1.98x        1.00x      1.83x      1.55 ns
            copy 16-bit character   2.83x  2.29x        1.00x      1.33x      2.22 ns
            copy 21-bit character   2.01x  1.63x        1.00x      1.51x      3.82 ns
            7-in-16-bit character   5.02x  3.25x        1.00x      1.61x      0.69 ns
            7-in-32-bit character   2.24x  1.49x        1.00x      1.05x      1.89 ns
            11-in-32-bit character  3.84x  2.93x        1.00x      1.67x      1.53 ns
            16-in-32-bit character  2.92x  3.85x        1.00x      1.37x      3.01 ns
            utf-8-sig character     3.49x  2.12x        1.00x      1.02x      0.54 ns
            utf-16le character      1.67x  1.00x        2.35x      2.35x      1.78 ns
            utf-16be character      1.58x  1.00x        2.20x      2.15x      2.11 ns
            utf-32le character      1.38x  1.00x        2.39x      2.21x      3.76 ns
            utf-32be character      1.34x  1.00x        2.24x      2.09x      4.22 ns
            double quote escape     5.08x  4.92x        1.00x      2.92x      1.21 ns
            backslash escape        5.19x  4.87x        1.00x      2.98x      1.20 ns
            character escape        5.76x  4.99x        1.00x      2.96x      1.21 ns
            7-bit escape            2.82x  3.51x        1.00x      1.64x      3.83 ns
            8-bit escape            2.24x  2.78x        1.00x      1.83x      4.84 ns
            11-bit escape           2.44x  2.95x        1.00x      1.77x      4.73 ns
            16-bit escape           1.90x  2.37x        1.00x      1.45x      6.01 ns
            21-bit escape           2.40x  2.53x        1.00x      1.48x      9.57 ns
            null                    2.30x  2.90x        1.00x      1.31x      9.15 ns
            boolean                 2.16x  2.90x        1.00x      1.32x      9.14 ns
            empty string            2.25x  2.69x        1.00x      1.27x     13.40 ns
            zero float              2.45x  1.83x        1.05x      1.00x     40.42 ns
            fixed-point float       2.47x  1.78x        1.00x      1.02x     41.79 ns
            scientific float        2.68x  1.87x        1.01x      1.00x     41.25 ns
            minimum float           8.56x  1.78x        1.00x      1.05x     47.67 ns
            <minimum float         13.74x  2.19x        1.00x      1.06x     49.60 ns
            maximum float           9.65x  2.74x        1.02x      1.00x     55.05 ns
            >maximum float          5.27x  1.00x [#d2]_ 5.37x [#d3]_ DNF    126.88 ns
            32-bit (+) integer      5.09x  2.61x        1.10x      1.00x     13.36 ns
            32-bit (-) integer      5.01x  2.62x        1.02x      1.00x     14.29 ns
            64-bit (+) integer      2.34x  1.70x        1.01x      1.00x     46.88 ns
            64-bit (-) integer      2.41x  1.61x        1.02x      1.00x     46.51 ns
            >64-bit (+) integer     1.39x  1.16x        1.00x      1.75x    110.76 ns
            >64-bit (-) integer     1.42x  1.22x        1.00x      1.43x    109.44 ns
            empty list              1.24x  1.35x        1.00x      1.00x     61.99 ns
            non-empty list          1.41x  1.61x        1.07x      1.00x     81.02 ns
            empty dictionary        1.23x  1.33x        1.00x      1.04x     62.00 ns
            non-empty dictionary    1.26x  1.30x        1.00x      1.01x    149.46 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            37.00x  9.59x        1.00x      1.44x      0.10 ns
            inner space             6.98x  9.50x        1.00x      1.29x      0.10 ns
            7-bit character         5.09x  3.74x        1.50x      1.00x      0.35 ns
            8-bit character         2.08x  1.80x        1.00x      1.28x      1.66 ns
            11-bit character        2.72x  2.09x        1.00x      1.11x      1.54 ns
            16-bit character        2.88x  2.35x        1.16x      1.00x      1.84 ns
            21-bit character        2.16x  1.69x        1.11x      1.00x      3.42 ns
            copy 7-bit character    3.45x  2.54x        1.00x      1.53x      0.52 ns
            copy 8-bit character    2.07x  1.79x        1.00x      1.73x      1.67 ns
            copy 11-bit character   2.72x  2.10x        1.00x      1.58x      1.54 ns
            copy 16-bit character   2.48x  2.05x        1.00x      1.74x      2.13 ns
            copy 21-bit character   1.96x  1.53x        1.00x      1.29x      3.80 ns
            7-in-16-bit character   4.67x  3.25x        1.00x      1.62x      0.67 ns
            7-in-32-bit character   2.10x  1.24x        1.00x      1.13x      1.90 ns
            11-in-32-bit character  3.71x  2.61x        1.00x      2.05x      1.58 ns
            16-in-32-bit character  3.35x  2.62x        1.00x      1.51x      2.21 ns
            utf-8-sig character     3.47x  2.59x        1.00x      1.02x      0.54 ns
            utf-16le character      1.52x  1.00x        2.09x      2.01x      1.82 ns
            utf-16be character      1.46x  1.00x        2.23x      1.86x      2.06 ns
            utf-32le character      1.38x  1.00x        2.35x      2.11x      4.36 ns
            utf-32be character      1.37x  1.00x        2.32x      2.04x      4.47 ns
            double quote escape     3.58x  3.63x        1.00x      2.42x      1.72 ns
            backslash escape        4.60x  3.63x        1.00x      2.16x      1.74 ns
            character escape        4.57x  4.03x        1.00x      2.16x      1.56 ns
            7-bit escape            3.98x  3.63x        1.00x      1.63x      3.58 ns
            8-bit escape            3.08x  2.87x        1.00x      1.85x      4.61 ns
            11-bit escape           3.00x  2.75x        1.00x      1.55x      5.26 ns
            16-bit escape           3.04x  2.71x        1.00x      1.75x      5.18 ns
            21-bit escape           2.65x  2.36x        1.00x      1.46x     10.24 ns
            null                    2.37x  2.78x        1.00x      1.30x      9.16 ns
            boolean                 2.37x  2.98x        1.00x      1.01x      9.30 ns
            empty string            2.43x  2.60x        1.00x      1.29x     13.14 ns
            zero float              2.37x  1.82x        1.00x      1.00x     38.50 ns
            fixed-point float       2.45x  1.81x        1.00x      1.01x     38.34 ns
            scientific float        2.59x  2.00x        1.02x      1.00x     38.19 ns
            minimum float          10.64x  1.95x        1.00x      1.08x     40.63 ns
            <minimum float         16.48x  2.02x        1.00x      1.02x     39.66 ns
            maximum float           9.73x  2.91x        1.01x      1.00x     47.27 ns
            >maximum float          5.34x  1.00x [#e2]_ 5.39x [#e3]_ DNF    136.12 ns
            32-bit (+) integer      4.03x  2.11x        1.13x      1.00x     15.86 ns
            32-bit (-) integer      4.90x  2.67x        1.33x      1.00x     13.41 ns
            64-bit (+) integer      2.56x  1.71x        1.03x      1.00x     43.27 ns
            64-bit (-) integer      2.69x  1.86x        1.06x      1.00x     41.55 ns
            >64-bit (+) integer     1.35x  1.20x        1.00x      1.62x    119.27 ns
            >64-bit (-) integer     1.28x  1.21x        1.00x      1.31x    119.83 ns
            empty list              1.26x  1.37x        1.00x      1.01x     54.40 ns
            non-empty list          1.35x  1.48x        1.00x      1.04x     77.20 ns
            empty dictionary        1.23x  1.37x        1.00x      1.03x     54.60 ns
            non-empty dictionary    1.24x  1.26x        1.00x      1.05x    141.21 ns
            ====================== ====== ====== ============ ========== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========== ============
            case                     json jsonyx fastsimdjson      rjson fastest time
            ====================== ====== ====== ============ ========== ============
            outer space            44.02x 14.37x        1.00x      1.30x      0.10 ns
            inner space            14.16x 14.30x        1.00x      1.29x      0.10 ns
            7-bit character         4.67x  3.93x        1.64x      1.00x      0.34 ns
            8-bit character         1.95x  1.79x        1.00x      1.41x      1.65 ns
            11-bit character        2.59x  2.11x        1.00x      1.19x      1.52 ns
            16-bit character        2.96x  2.54x        1.18x      1.00x      1.79 ns
            21-bit character        1.85x  1.54x        1.00x      1.01x      3.76 ns
            copy 7-bit character    2.95x  2.50x        1.00x      1.54x      0.53 ns
            copy 8-bit character    1.95x  1.79x        1.00x      1.89x      1.66 ns
            copy 11-bit character   2.60x  2.13x        1.00x      1.74x      1.52 ns
            copy 16-bit character   2.52x  2.17x        1.00x      1.48x      2.11 ns
            copy 21-bit character   1.85x  1.54x        1.00x      1.45x      3.77 ns
            7-in-16-bit character   3.68x  2.78x        1.00x      1.38x      0.79 ns
            7-in-32-bit character   1.84x  1.22x        1.00x      1.05x      1.89 ns
            11-in-32-bit character  3.47x  2.66x        1.00x      1.66x      1.54 ns
            16-in-32-bit character  3.17x  2.64x        1.00x      1.71x      2.20 ns
            utf-8-sig character     3.13x  3.24x        1.18x      1.00x      0.54 ns
            utf-16le character      1.62x  1.00x        2.13x      2.10x      1.73 ns
            utf-16be character      1.36x  1.00x        2.00x      1.95x      2.01 ns
            utf-32le character      1.27x  1.00x        2.35x      2.23x      4.27 ns
            utf-32be character      1.27x  1.00x        2.37x      2.21x      4.30 ns
            double quote escape     5.00x  3.96x        1.00x      1.82x      1.57 ns
            backslash escape        5.04x  3.93x        1.00x      1.81x      1.56 ns
            character escape        4.99x  3.90x        1.00x      1.89x      1.57 ns
            7-bit escape            4.17x  3.75x        1.00x      1.40x      3.60 ns
            8-bit escape            3.20x  2.87x        1.00x      1.74x      4.61 ns
            11-bit escape           2.90x  2.75x        1.00x      1.44x      5.26 ns
            16-bit escape           2.95x  2.79x        1.00x      1.58x      5.16 ns
            21-bit escape           2.58x  2.31x        1.00x      1.40x     10.24 ns
            null                    2.14x  2.78x        1.00x      1.30x      9.20 ns
            boolean                 2.16x  2.67x        1.00x      1.06x      9.26 ns
            empty string            2.40x  2.75x        1.00x      1.36x     13.16 ns
            zero float              2.51x  1.86x        1.13x      1.00x     41.04 ns
            fixed-point float       2.76x  1.74x        1.00x      1.08x     37.76 ns
            scientific float        2.58x  1.96x        1.08x      1.00x     36.00 ns
            minimum float           9.39x  1.90x        1.00x      1.09x     40.75 ns
            <minimum float         14.15x  1.89x        1.00x      1.02x     39.98 ns
            maximum float           8.53x  2.08x        1.00x      1.00x     47.66 ns
            >maximum float          6.41x  1.00x [#f2]_ 6.45x [#f3]_ DNF     98.78 ns
            32-bit (+) integer      4.59x  2.46x        1.17x      1.00x     13.53 ns
            32-bit (-) integer      5.17x  2.72x        1.27x      1.00x     12.43 ns
            64-bit (+) integer      2.55x  1.60x        1.03x      1.00x     41.50 ns
            64-bit (-) integer      2.62x  1.67x        1.08x      1.00x     40.55 ns
            >64-bit (+) integer     1.35x  1.19x        1.00x      1.68x    117.14 ns
            >64-bit (-) integer     1.35x  1.20x        1.00x      1.38x    116.50 ns
            empty list              1.22x  1.44x        1.00x      1.01x     54.10 ns
            non-empty list          1.33x  1.52x        1.00x      1.02x     75.09 ns
            empty dictionary        1.25x  1.47x        1.00x      1.00x     52.53 ns
            non-empty dictionary    1.12x  1.20x        1.00x      1.00x    155.71 ns
            ====================== ====== ====== ============ ========== ============

.. warning:: The Python version of :mod:`jsonyx` is up to 58.20x slower for
    encoding, 190.50x for incremental encoding and 83.53x for decoding, so make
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