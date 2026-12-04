Benchmark (Dec 4, 2026)
=======================

Benchmark code: https://github.com/nineteendo/jsonyx/blob/main/bench/__main__.py

For performance-critical applications, we recommend using:

- :pypi:`fastsimdjson`, :pypi:`orjson` or :pypi:`msgspec` for JSON encoding and
  decoding
- :pypi:`fastsimdjson` or :pypi:`rapidjson` for writing JSON incrementally

Encoding JSON
-------------

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.230}*{2}{>{\raggedleft}\Y{.125}}>{\raggedleft}\Y{.145}*{3}{>{\raggedleft\arraybackslash}\Y{.125}}
    .. table::
        :class: longtable r2 r3 r4 r5 r6 r7

        ====================== ====== ====== ============ ======= ========== ============
        case                     json jsonyx fastsimdjson msgspec     orjson fastest time
        ====================== ====== ====== ============ ======= ========== ============
        7-bit character        10.05x  2.83x        1.38x   1.00x      1.19x      0.38 ns
        8-bit character         6.21x  2.51x        1.00x   3.04x      3.14x      0.67 ns
        11-bit character        3.50x  1.91x        1.00x   1.48x      1.63x      1.62 ns
        16-bit character        3.19x  1.76x        1.00x   1.72x      1.87x      1.87 ns
        21-bit character        2.15x  1.15x        1.00x   1.36x      1.46x      3.53 ns
        7-in-16-bit character   5.07x  2.43x        1.18x   1.00x      1.09x      1.11 ns
        7-in-32-bit character   8.75x  4.01x        1.00x   2.40x      2.49x      0.74 ns
        11-in-32-bit character  4.06x  1.83x        1.00x   1.67x      1.84x      1.61 ns
        16-in-32-bit character  3.61x  1.85x        1.00x   2.05x      2.12x      2.03 ns
        double quote escape     1.53x  1.47x        1.00x   2.38x      2.44x      2.08 ns
        backslash escape        1.41x  1.36x        1.00x   2.40x      2.44x      2.06 ns
        character escape        1.63x  1.58x        1.00x   2.38x      2.42x      2.07 ns
        7-bit escape            2.23x  2.66x        1.00x   3.65x      2.25x      2.38 ns
        null                    6.12x  6.51x        1.22x   2.31x      1.00x      3.89 ns
        boolean                 5.45x  5.36x        1.37x   2.20x      1.00x      4.77 ns
        empty string            5.45x  5.57x        1.40x   1.35x      1.00x      4.91 ns
        fixed-point float      13.39x  9.83x        1.52x   1.08x      1.00x      7.14 ns
        scientific float       10.82x  9.50x        1.16x   1.90x      1.00x     28.65 ns
        minimum float          23.05x 21.43x        1.19x   1.00x      1.44x     23.60 ns
        maximum float          64.49x 63.39x        1.00x   1.23x      1.03x     30.34 ns
        32-bit (+) integer     10.25x 10.49x        1.26x   1.10x      1.00x      4.53 ns
        32-bit (-) integer      9.70x  9.73x        1.16x   1.16x      1.00x      4.86 ns
        64-bit (+) integer      5.20x  5.28x        1.38x   1.00x      2.66x     13.30 ns
        64-bit (-) integer      5.07x  5.09x        1.43x   1.00x      2.66x     13.60 ns
        >64-bit (+) integer     1.00x  1.01x   [#a1]_ DNF   1.13x [#a1]_ DNF     91.70 ns
        >64-bit (-) integer     1.00x  1.00x   [#a1]_ DNF   1.10x [#a1]_ DNF     93.55 ns
        empty list              7.48x  8.27x        1.84x   1.24x      1.00x      4.21 ns
        non-empty list         12.30x  4.43x        1.25x   1.58x      1.00x     11.57 ns
        empty dictionary        6.53x  8.36x        1.70x   1.37x      1.00x      4.44 ns
        non-empty dictionary    8.27x  3.97x        1.25x   1.44x      1.00x     21.01 ns
        ====================== ====== ====== ============ ======= ========== ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character        10.02x  3.03x        1.31x   1.00x      1.22x      0.39 ns
            8-bit character         7.47x  3.00x        1.00x   4.47x      4.63x      0.56 ns
            11-bit character        3.52x  2.15x        1.00x   1.65x      1.77x      1.47 ns
            16-bit character        3.88x  2.51x        1.00x   2.56x      2.82x      1.60 ns
            21-bit character        2.20x  1.00x        1.17x   1.22x      1.32x      3.58 ns
            7-in-16-bit character   5.07x  2.52x        1.25x   1.00x      1.09x      1.05 ns
            7-in-32-bit character   9.19x  3.58x        1.00x   2.40x      2.48x      0.75 ns
            11-in-32-bit character  4.37x  1.62x        1.00x   1.55x      1.62x      1.52 ns
            16-in-32-bit character  3.68x  1.63x        1.00x   1.76x      1.89x      2.03 ns
            double quote escape     1.71x  1.46x        1.00x   2.27x      2.43x      2.07 ns
            backslash escape        1.58x  1.31x        1.00x   2.48x      2.35x      2.14 ns
            character escape        1.64x  1.69x        1.00x   2.40x      2.30x      2.21 ns
            7-bit escape            3.37x  3.57x        1.00x   4.67x      3.02x      1.78 ns
            null                    5.96x  6.35x        1.22x   1.39x      1.00x      3.88 ns
            boolean                 4.74x  4.25x        1.05x   1.38x      1.00x      5.59 ns
            empty string           12.81x  6.28x        1.34x   1.43x      1.00x      5.27 ns
            fixed-point float      16.11x 11.77x        1.34x   1.03x      1.00x      7.46 ns
            scientific float       10.93x 10.62x        1.16x   1.87x      1.00x     28.67 ns
            minimum float          26.30x 26.01x        1.19x   1.00x      1.44x     23.18 ns
            maximum float          66.59x 66.69x        1.00x   1.24x      1.03x     30.35 ns
            32-bit (+) integer     10.62x 10.14x        1.38x   1.17x      1.00x      4.55 ns
            32-bit (-) integer     10.29x  9.82x        1.38x   1.26x      1.00x      4.78 ns
            64-bit (+) integer      5.21x  5.02x        1.53x   1.00x      2.67x     13.21 ns
            64-bit (-) integer      5.30x  4.93x        1.54x   1.00x      2.64x     13.58 ns
            >64-bit (+) integer     1.03x  1.00x   [#b1]_ DNF   1.22x [#b1]_ DNF     88.79 ns
            >64-bit (-) integer     1.03x  1.00x   [#b1]_ DNF   1.20x [#b1]_ DNF     91.34 ns
            empty list              7.12x  8.28x        1.48x   1.15x      1.00x      4.43 ns
            non-empty list         12.02x  4.40x        1.06x   1.18x      1.00x     11.91 ns
            empty dictionary        6.48x  8.34x        1.56x   1.14x      1.00x      4.42 ns
            non-empty dictionary   10.94x  4.40x        1.19x   1.38x      1.00x     19.47 ns
            ====================== ====== ====== ============ ======= ========== ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character         9.87x  2.62x        1.29x   1.00x      1.12x      0.42 ns
            8-bit character         7.77x  3.33x        1.00x   2.96x      3.11x      0.68 ns
            11-bit character        3.94x  2.25x        1.00x   1.69x      1.81x      1.43 ns
            16-bit character        4.16x  2.65x        1.00x   2.47x      2.83x      1.59 ns
            21-bit character        1.98x  1.21x        1.00x   1.28x      1.45x      4.12 ns
            7-in-16-bit character   4.29x  2.43x        1.00x   1.03x      1.17x      1.31 ns
            7-in-32-bit character   9.07x  4.52x        1.00x   2.70x      2.76x      0.76 ns
            11-in-32-bit character  4.08x  2.12x        1.00x   1.45x      1.60x      1.53 ns
            16-in-32-bit character  4.40x  2.41x        1.00x   2.36x      2.44x      2.04 ns
            double quote escape     1.82x  1.96x        1.00x   2.56x      2.48x      2.04 ns
            backslash escape        1.86x  1.75x        1.00x   2.51x      2.42x      2.07 ns
            character escape        1.69x  1.68x        1.00x   2.56x      2.39x      2.28 ns
            7-bit escape            2.74x  2.97x        1.00x   3.15x      2.12x      2.55 ns
            null                    6.21x  6.25x        1.48x   1.48x      1.00x      3.89 ns
            boolean                 4.62x  4.94x        1.26x   1.30x      1.00x      5.39 ns
            empty string           10.11x  5.18x        1.31x   1.43x      1.00x      5.25 ns
            fixed-point float      14.52x 10.81x        1.55x   1.04x      1.00x      7.21 ns
            scientific float       10.41x  9.58x        1.19x   2.13x      1.00x     29.07 ns
            minimum float          23.36x 22.59x        1.21x   1.00x      1.44x     23.24 ns
            maximum float          71.69x 70.91x        1.00x   1.24x      1.03x     30.19 ns
            32-bit (+) integer     14.00x 15.76x        1.35x   1.14x      1.00x      4.77 ns
            32-bit (-) integer     13.31x 14.94x        1.31x   1.15x      1.00x      5.17 ns
            64-bit (+) integer      6.39x  6.89x        1.52x   1.00x      2.59x     13.62 ns
            64-bit (-) integer      6.18x  6.81x        1.54x   1.00x      2.59x     13.94 ns
            >64-bit (+) integer     1.23x  1.33x   [#c1]_ DNF   1.00x [#c1]_ DNF     91.36 ns
            >64-bit (-) integer     1.24x  1.32x   [#c1]_ DNF   1.00x [#c1]_ DNF     90.90 ns
            empty list              7.38x  8.64x        1.80x   1.18x      1.00x      4.40 ns
            non-empty list         11.44x  4.40x        1.23x   1.36x      1.00x     12.10 ns
            empty dictionary        6.97x  8.34x        1.63x   1.14x      1.00x      4.42 ns
            non-empty dictionary   10.28x  4.53x        1.20x   1.41x      1.00x     19.65 ns
            ====================== ====== ====== ============ ======= ========== ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character         5.89x  2.98x        1.29x   1.00x      1.20x      0.39 ns
            8-bit character         4.50x  2.60x        1.00x   3.09x      3.33x      0.69 ns
            11-bit character        3.81x  2.53x        1.00x   2.00x      2.11x      1.52 ns
            16-bit character        3.10x  2.04x        1.00x   1.88x      2.04x      1.84 ns
            21-bit character        2.12x  1.27x        1.00x   1.36x      1.44x      3.56 ns
            7-in-16-bit character   3.52x  2.39x        1.00x   1.03x      1.09x      1.33 ns
            7-in-32-bit character   8.01x  4.57x        1.00x   2.72x      2.80x      0.74 ns
            11-in-32-bit character  4.08x  2.41x        1.00x   1.79x      1.93x      1.64 ns
            16-in-32-bit character  3.56x  2.07x        1.00x   1.97x      2.12x      2.03 ns
            double quote escape     1.21x  1.92x        1.00x   2.26x      2.44x      2.08 ns
            backslash escape        1.39x  1.70x        1.00x   2.25x      2.40x      2.09 ns
            character escape        1.50x  1.92x        1.00x   2.25x      2.40x      2.09 ns
            7-bit escape            2.42x  3.69x        1.00x   4.40x      2.96x      1.79 ns
            null                    4.59x  5.13x        1.00x   1.23x      1.07x      4.57 ns
            boolean                 4.22x  5.14x        1.16x   1.39x      1.00x      5.05 ns
            empty string           10.23x  5.24x        1.33x   1.65x      1.00x      4.96 ns
            fixed-point float      11.53x  9.24x        1.37x   1.00x      1.05x      7.59 ns
            scientific float       10.67x  9.85x        1.20x   1.86x      1.00x     28.61 ns
            minimum float          24.13x 22.94x        1.25x   1.00x      1.49x     22.38 ns
            maximum float          67.81x 67.12x        1.00x   1.20x      1.02x     30.49 ns
            32-bit (+) integer     13.69x 16.15x        1.19x   1.02x      1.00x      5.33 ns
            32-bit (-) integer     13.09x 15.38x        1.12x   1.00x      1.01x      5.74 ns
            64-bit (+) integer      6.87x  7.87x        1.32x   1.00x      2.61x     13.64 ns
            64-bit (-) integer      7.11x  8.13x        1.36x   1.00x      2.63x     13.53 ns
            >64-bit (+) integer     1.25x  1.27x   [#d1]_ DNF   1.00x [#d1]_ DNF    102.57 ns
            >64-bit (-) integer     1.20x  1.29x   [#d1]_ DNF   1.00x [#d1]_ DNF    101.33 ns
            empty list              5.84x  7.06x        1.51x   1.06x      1.00x      5.11 ns
            non-empty list         12.02x  4.37x        1.34x   1.40x      1.00x     10.96 ns
            empty dictionary        5.56x  7.76x        1.46x   1.00x      1.06x      4.87 ns
            non-empty dictionary   10.02x  4.43x        1.08x   1.35x      1.00x     19.56 ns
            ====================== ====== ====== ============ ======= ========== ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character        11.37x  2.68x        1.32x   1.00x      1.16x      0.40 ns
            8-bit character         8.36x  3.10x        1.00x   3.53x      3.82x      0.62 ns
            11-bit character        3.83x  2.20x        1.00x   1.72x      1.82x      1.54 ns
            16-bit character        4.24x  2.55x        1.00x   2.53x      2.67x      1.57 ns
            21-bit character        2.31x  1.35x        1.00x   1.50x      1.59x      3.53 ns
            7-in-16-bit character   5.16x  2.27x        1.19x   1.00x      1.16x      1.08 ns
            7-in-32-bit character   9.10x  4.61x        1.00x   2.37x      2.45x      0.75 ns
            11-in-32-bit character  4.43x  2.35x        1.00x   1.91x      2.04x      1.65 ns
            16-in-32-bit character  3.60x  1.98x        1.00x   1.98x      2.03x      2.11 ns
            double quote escape     1.65x  1.48x        1.00x   2.30x      2.45x      2.05 ns
            backslash escape        1.79x  1.37x        1.00x   2.34x      2.49x      2.03 ns
            character escape        1.44x  1.82x        1.00x   2.61x      2.46x      2.04 ns
            7-bit escape            3.41x  3.32x        1.00x   4.41x      3.01x      1.78 ns
            null                   11.14x  5.37x        1.10x   1.46x      1.00x      4.16 ns
            boolean                 9.96x  5.11x        1.17x   1.56x      1.00x      4.80 ns
            empty string           15.58x  5.25x        1.30x   1.66x      1.00x      4.93 ns
            fixed-point float      14.51x  8.17x        1.21x   1.00x      1.03x      7.64 ns
            scientific float       10.42x  8.86x        1.19x   1.87x      1.00x     28.65 ns
            minimum float          25.22x 23.28x        1.17x   1.00x      1.42x     23.56 ns
            maximum float          66.86x 65.26x        1.00x   1.26x      1.04x     29.82 ns
            32-bit (+) integer     21.14x 16.01x        2.34x   1.26x      1.00x      4.78 ns
            32-bit (-) integer     18.11x 13.75x        2.12x   1.55x      1.00x      5.63 ns
            64-bit (+) integer      7.95x  6.45x        1.33x   1.00x      2.41x     14.64 ns
            64-bit (-) integer      7.47x  6.32x        1.27x   1.00x      2.25x     15.90 ns
            >64-bit (+) integer     1.46x  1.30x   [#e1]_ DNF   1.00x [#e1]_ DNF     92.70 ns
            >64-bit (-) integer     1.54x  1.29x   [#e1]_ DNF   1.00x [#e1]_ DNF     93.73 ns
            empty list             10.86x  7.02x        1.28x   1.00x      1.00x      4.88 ns
            non-empty list         13.89x  4.07x        1.02x   1.21x      1.00x     12.21 ns
            empty dictionary       10.26x  6.72x        1.21x   1.01x      1.00x      5.14 ns
            non-empty dictionary   16.55x  4.05x        1.00x   1.25x      1.02x     20.39 ns
            ====================== ====== ====== ============ ======= ========== ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ======= ========== ============
            case                     json jsonyx fastsimdjson msgspec     orjson fastest time
            ====================== ====== ====== ============ ======= ========== ============
            7-bit character        10.44x  3.86x        1.24x   1.00x      1.18x      0.41 ns
            8-bit character        10.24x  3.84x        1.00x   3.84x      4.10x      0.59 ns
            11-bit character        3.15x  2.05x        1.00x   1.69x      1.81x      1.57 ns
            16-bit character        3.22x  2.27x        1.00x   2.27x      2.40x      1.78 ns
            21-bit character        1.59x  1.05x        1.00x   1.21x      1.32x      4.54 ns
            7-in-16-bit character   4.87x  2.77x        1.23x   1.00x      1.34x      1.11 ns
            7-in-32-bit character   9.09x  5.52x        1.00x   2.72x      2.81x      0.75 ns
            11-in-32-bit character  4.26x  2.59x        1.00x   2.12x      2.25x      1.50 ns
            16-in-32-bit character  3.15x  2.01x        1.00x   1.88x      2.04x      2.12 ns
            double quote escape     1.83x  1.62x        1.00x   2.32x      2.47x      2.03 ns
            backslash escape        2.29x  1.62x        1.00x   2.61x      2.48x      2.03 ns
            character escape        1.97x  1.73x        1.00x   2.59x      2.46x      2.03 ns
            7-bit escape            3.11x  3.52x        1.00x   4.62x      3.03x      1.78 ns
            null                   10.03x  6.38x        1.07x   1.50x      1.00x      4.17 ns
            boolean                 9.18x  5.60x        1.21x   1.55x      1.00x      4.78 ns
            empty string           15.82x  6.78x        1.34x   1.66x      1.00x      4.92 ns
            fixed-point float      14.09x  8.74x        1.25x   1.00x      1.03x      7.56 ns
            scientific float       10.16x  8.71x        1.17x   1.87x      1.00x     28.66 ns
            minimum float          23.37x 21.76x        1.22x   1.00x      1.47x     22.76 ns
            maximum float          69.78x 68.82x        1.00x   1.13x      1.04x     29.94 ns
            32-bit (+) integer     20.05x 17.38x        2.34x   1.27x      1.00x      4.78 ns
            32-bit (-) integer     17.25x 14.60x        2.14x   1.53x      1.00x      5.62 ns
            64-bit (+) integer      7.96x  6.94x        1.42x   1.00x      2.45x     14.27 ns
            64-bit (-) integer      8.73x  7.98x        1.51x   1.00x      2.74x     13.16 ns
            >64-bit (+) integer     1.52x  1.45x   [#f1]_ DNF   1.00x [#f1]_ DNF     90.25 ns
            >64-bit (-) integer     1.63x  1.34x   [#f1]_ DNF   1.00x [#f1]_ DNF     92.17 ns
            empty list             11.10x  8.34x        1.26x   1.02x      1.00x      4.90 ns
            non-empty list         13.05x  4.62x        1.03x   1.16x      1.00x     12.17 ns
            empty dictionary       10.45x  8.21x        1.25x   1.00x      1.05x      4.88 ns
            non-empty dictionary   14.17x  4.75x        1.04x   1.21x      1.00x     20.56 ns
            ====================== ====== ====== ============ ======= ========== ============

Writing JSON Incrementally
--------------------------

.. versionadded:: 2.7

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.230}*{5}{>{\raggedleft\arraybackslash}\Y{.154}}
    .. table::
        :class: longtable r2 r3 r4 r5 r6

        ====================== ====== ====== ============ ========= ============
        case                     json jsonyx fastsimdjson rapidjson fastest time
        ====================== ====== ====== ============ ========= ============
        7-bit character         5.21x  1.03x [#a2]_ 1.00x     3.13x      0.71 ns
        8-bit character         7.10x  1.00x        1.40x    13.22x      0.50 ns
        11-bit character        5.53x  1.60x        1.00x     8.95x      0.78 ns
        16-bit character        5.49x  1.58x        1.00x    12.40x      0.78 ns
        21-bit character        8.15x  1.00x        1.53x    23.17x      0.59 ns
        7-in-16-bit character   6.13x  1.88x        1.00x     3.67x      0.78 ns
        7-in-32-bit character   6.44x  1.00x        1.08x     3.73x      0.83 ns
        11-in-32-bit character  7.74x  1.00x        1.50x    11.74x      0.63 ns
        16-in-32-bit character  7.78x  1.00x        1.50x    16.42x      0.63 ns
        double quote escape     1.22x  1.00x        1.70x     2.77x      2.34 ns
        backslash escape        1.30x  1.06x        1.00x     3.31x      1.98 ns
        character escape        1.54x  1.29x        1.00x     3.27x      1.99 ns
        7-bit escape            1.31x  1.16x        1.00x     4.76x      3.30 ns
        null                   20.74x  9.62x        1.00x     1.63x     10.07 ns
        boolean                23.97x  9.16x        1.00x     1.76x     10.66 ns
        empty string           14.25x 12.09x        1.00x     1.48x     15.74 ns
        fixed-point float      30.63x 11.81x        1.00x     5.81x     16.08 ns
        scientific float       24.52x 13.99x        1.00x    10.56x     28.80 ns
        minimum float          27.91x 18.74x        1.00x    15.90x     34.23 ns
        maximum float          83.35x 72.52x        1.00x    70.24x     28.39 ns
        32-bit (+) integer     21.51x 10.40x        1.00x     4.51x     16.25 ns
        32-bit (-) integer     19.36x  9.51x        1.00x     4.25x     18.07 ns
        64-bit (+) integer     16.76x  8.48x        1.00x     5.00x     22.38 ns
        64-bit (-) integer     16.39x  8.37x        1.00x     5.16x     22.65 ns
        >64-bit (+) integer     3.35x  1.77x        1.00x     1.30x    118.97 ns
        >64-bit (-) integer     3.39x  1.79x        1.00x     1.41x    117.37 ns
        empty list             27.01x  7.13x        1.00x     1.00x     22.26 ns
        non-empty list         34.34x  6.70x        1.00x     1.11x     32.52 ns
        empty dictionary       33.05x  7.62x        1.00x     1.40x     21.50 ns
        non-empty dictionary   31.32x  8.02x        1.00x     1.28x     51.71 ns
        ====================== ====== ====== ============ ========= ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.02x  1.00x [#b2]_ 1.02x     2.95x      0.74 ns
            8-bit character         6.50x  1.00x        1.41x    13.80x      0.50 ns
            11-bit character        4.93x  1.59x        1.00x     9.61x      0.78 ns
            16-bit character        4.88x  1.58x        1.00x    14.55x      0.78 ns
            21-bit character        9.13x  1.00x        1.51x    23.32x      0.59 ns
            7-in-16-bit character   5.79x  1.88x        1.00x     3.79x      0.78 ns
            7-in-32-bit character   6.98x  1.00x        1.08x     3.76x      0.83 ns
            11-in-32-bit character  8.74x  1.00x        1.50x    11.70x      0.63 ns
            16-in-32-bit character  8.72x  1.00x        1.49x    17.37x      0.63 ns
            double quote escape     1.37x  1.00x        1.11x     2.98x      2.34 ns
            backslash escape        1.56x  1.07x        1.00x     3.60x      1.96 ns
            character escape        1.09x  1.00x        1.15x     2.29x      3.04 ns
            7-bit escape            1.53x  1.17x        1.00x     4.88x      3.28 ns
            null                   20.21x 10.43x        1.00x     1.76x      9.38 ns
            boolean                19.04x  9.22x        1.00x     1.77x     10.63 ns
            empty string           12.87x 12.36x        1.00x     1.38x     15.50 ns
            fixed-point float      29.98x 11.86x        1.00x     5.76x     15.92 ns
            scientific float       26.18x 16.51x        1.00x    11.56x     27.09 ns
            minimum float          30.59x 23.07x        1.00x    18.70x     32.52 ns
            maximum float          85.57x 76.25x        1.00x    72.73x     28.29 ns
            32-bit (+) integer     21.45x 11.23x        1.00x     5.06x     15.92 ns
            32-bit (-) integer     19.78x 10.36x        1.00x     4.83x     17.21 ns
            64-bit (+) integer     15.74x  8.47x        1.00x     5.22x     23.11 ns
            64-bit (-) integer     14.59x  8.05x        1.00x     4.95x     24.47 ns
            >64-bit (+) integer     3.14x  1.77x        1.00x     1.32x    121.63 ns
            >64-bit (-) integer     3.11x  1.77x        1.00x     1.32x    123.13 ns
            empty list             25.72x  7.27x        1.06x     1.00x     22.39 ns
            non-empty list         33.67x  6.53x        1.00x     1.11x     33.08 ns
            empty dictionary       28.90x  7.22x        1.00x     1.34x     22.61 ns
            non-empty dictionary   27.72x  7.84x        1.00x     1.21x     53.15 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.37x  1.00x [#c2]_ 1.02x     2.55x      0.74 ns
            8-bit character         7.02x  1.00x        1.42x    13.53x      0.50 ns
            11-bit character        6.27x  1.87x        1.00x     9.05x      0.78 ns
            16-bit character        5.46x  1.87x        1.00x    16.08x      0.78 ns
            21-bit character        5.58x  1.18x        1.00x    19.01x      0.90 ns
            7-in-16-bit character   5.81x  2.19x        1.00x     3.70x      0.78 ns
            7-in-32-bit character   6.17x  1.46x        1.00x     3.48x      0.90 ns
            11-in-32-bit character  5.36x  1.16x        1.00x     7.27x      0.95 ns
            16-in-32-bit character  5.28x  1.16x        1.00x    14.80x      0.95 ns
            double quote escape     1.41x  1.51x        1.00x     2.95x      2.54 ns
            backslash escape        2.02x  1.41x        1.00x     3.17x      2.04 ns
            character escape        1.75x  1.60x        1.00x     3.22x      2.02 ns
            7-bit escape            1.46x  1.24x        1.00x     5.06x      3.30 ns
            null                   15.27x  9.01x        1.00x     1.82x      9.86 ns
            boolean                16.17x  8.61x        1.00x     1.93x     10.34 ns
            empty string           11.04x 12.06x        1.00x     1.67x     14.55 ns
            fixed-point float      26.93x 10.33x        1.00x     5.73x     15.88 ns
            scientific float       23.05x 13.89x        1.00x    11.04x     28.02 ns
            minimum float          25.58x 18.22x        1.00x    16.23x     34.65 ns
            maximum float          88.54x 79.26x        1.00x    77.99x     28.13 ns
            32-bit (+) integer     17.21x  9.22x        1.00x     4.24x     15.91 ns
            32-bit (-) integer     16.25x  8.76x        1.00x     4.21x     16.80 ns
            64-bit (+) integer     13.75x  7.48x        1.00x     4.59x     22.04 ns
            64-bit (-) integer     12.45x  6.90x        1.00x     4.42x     23.71 ns
            >64-bit (+) integer     3.25x  1.77x        1.00x     1.40x    100.70 ns
            >64-bit (-) integer     2.71x  1.54x        1.00x     1.27x    117.25 ns
            empty list             19.68x  6.39x        1.00x     1.04x     22.83 ns
            non-empty list         25.46x  5.85x        1.00x     1.25x     33.29 ns
            empty dictionary       23.69x  6.80x        1.00x     1.34x     22.77 ns
            non-empty dictionary   23.87x  7.47x        1.00x     1.39x     53.16 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         2.88x  1.00x [#d2]_ 1.03x     2.43x      0.74 ns
            8-bit character         4.05x  1.00x        1.41x    14.07x      0.50 ns
            11-bit character        4.87x  1.87x        1.00x     9.38x      0.78 ns
            16-bit character        4.91x  1.89x        1.00x    15.93x      0.78 ns
            21-bit character        5.35x  1.18x        1.00x    18.07x      0.90 ns
            7-in-16-bit character   4.60x  2.20x        1.00x     3.62x      0.78 ns
            7-in-32-bit character   5.12x  1.46x        1.00x     3.44x      0.90 ns
            11-in-32-bit character  5.15x  1.17x        1.00x     7.58x      0.95 ns
            16-in-32-bit character  5.05x  1.17x        1.00x    13.86x      0.95 ns
            double quote escape     1.05x  1.64x        1.00x     3.12x      2.01 ns
            backslash escape        1.06x  1.14x        1.00x     2.57x      2.45 ns
            character escape        1.38x  1.53x        1.00x     3.05x      2.06 ns
            7-bit escape            1.00x  1.21x        1.00x     4.78x      3.35 ns
            null                   15.53x  9.45x        1.00x     1.80x      9.88 ns
            boolean                16.58x  9.05x        1.00x     1.88x     10.36 ns
            empty string           11.51x 12.51x        1.00x     1.50x     14.83 ns
            fixed-point float      26.32x 10.56x        1.00x     5.98x     16.29 ns
            scientific float       21.46x 13.23x        1.00x    10.43x     30.27 ns
            minimum float          23.85x 17.00x        1.00x    14.79x     37.30 ns
            maximum float          85.66x 79.39x        1.00x    75.39x     28.34 ns
            32-bit (+) integer     19.81x 11.18x        1.00x     5.53x     14.55 ns
            32-bit (-) integer     17.11x  9.66x        1.00x     4.95x     16.88 ns
            64-bit (+) integer     15.22x  8.87x        1.00x     5.77x     19.95 ns
            64-bit (-) integer     15.19x  8.82x        1.00x     5.82x     20.12 ns
            >64-bit (+) integer     2.98x  1.81x        1.00x     1.42x    108.13 ns
            >64-bit (-) integer     3.01x  1.82x        1.00x     1.46x    107.86 ns
            empty list             21.64x  6.81x        1.04x     1.00x     22.04 ns
            non-empty list         28.04x  6.34x        1.00x     1.23x     31.89 ns
            empty dictionary       24.77x  6.96x        1.00x     1.27x     22.10 ns
            non-empty dictionary   26.08x  7.74x        1.00x     1.29x     51.65 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.97x  1.00x [#e2]_ 1.02x     2.44x      0.74 ns
            8-bit character         7.91x  1.00x        1.37x    13.16x      0.50 ns
            11-bit character        5.51x  1.58x        1.00x     9.09x      0.78 ns
            16-bit character        5.49x  1.58x        1.00x    15.64x      0.78 ns
            21-bit character        5.21x  1.07x        1.00x    16.71x      0.99 ns
            7-in-16-bit character   6.12x  1.64x        1.00x     3.90x      0.78 ns
            7-in-32-bit character   5.81x  1.32x        1.00x     2.83x      0.99 ns
            11-in-32-bit character  5.06x  1.06x        1.00x     7.34x      1.03 ns
            16-in-32-bit character  5.00x  1.06x        1.00x    12.02x      1.03 ns
            double quote escape     1.55x  1.19x        1.00x     3.41x      1.97 ns
            backslash escape        1.66x  1.06x        1.00x     3.37x      1.98 ns
            character escape        1.00x  1.15x        1.31x     2.57x      2.61 ns
            7-bit escape            1.33x  1.00x        1.52x     4.27x      3.82 ns
            null                   20.13x  8.87x        1.00x     1.69x      9.68 ns
            boolean                20.72x  8.32x        1.00x     1.82x     10.31 ns
            empty string           15.27x 12.51x        1.00x     1.57x     13.56 ns
            fixed-point float      29.67x 10.29x        1.00x     5.50x     14.98 ns
            scientific float       24.30x 13.68x        1.00x    10.67x     26.36 ns
            minimum float          30.11x 20.61x        1.00x    18.15x     31.66 ns
            maximum float          83.44x 71.53x        1.00x    69.56x     28.89 ns
            32-bit (+) integer     22.19x 10.06x        1.00x     4.49x     14.64 ns
            32-bit (-) integer     21.80x  9.84x        1.00x     4.58x     14.97 ns
            64-bit (+) integer     15.91x  7.55x        1.00x     4.67x     21.45 ns
            64-bit (-) integer     16.82x  7.90x        1.00x     4.98x     20.38 ns
            >64-bit (+) integer     3.76x  1.81x        1.00x     1.40x     98.59 ns
            >64-bit (-) integer     3.68x  1.78x        1.00x     1.39x    100.92 ns
            empty list             26.18x  6.70x        1.00x     1.05x     21.48 ns
            non-empty list         33.90x  6.20x        1.00x     1.20x     30.56 ns
            empty dictionary       29.76x  6.68x        1.00x     1.44x     21.01 ns
            non-empty dictionary   31.84x  7.38x        1.00x     1.33x     49.23 ns
            ====================== ====== ====== ============ ========= ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6

            ====================== ====== ====== ============ ========= ============
            case                     json jsonyx fastsimdjson rapidjson fastest time
            ====================== ====== ====== ============ ========= ============
            7-bit character         5.06x  1.58x [#f2]_ 1.00x     2.37x      0.80 ns
            8-bit character         6.24x  1.39x        1.00x    10.93x      0.74 ns
            11-bit character        4.73x  1.63x        1.00x     9.13x      0.78 ns
            16-bit character        4.25x  1.58x        1.00x    15.95x      0.78 ns
            21-bit character        4.27x  1.07x        1.00x    16.65x      0.99 ns
            7-in-16-bit character   4.54x  1.63x        1.00x     3.28x      0.79 ns
            7-in-32-bit character   4.28x  1.32x        1.00x     3.12x      0.99 ns
            11-in-32-bit character  4.11x  1.06x        1.00x     7.36x      1.03 ns
            16-in-32-bit character  3.95x  1.04x        1.00x    13.32x      1.07 ns
            double quote escape     1.86x  1.45x        1.00x     3.32x      2.02 ns
            backslash escape        2.21x  1.27x        1.00x     3.31x      2.03 ns
            character escape        1.78x  1.35x        1.00x     3.24x      2.07 ns
            7-bit escape            1.37x  1.23x        1.00x     5.73x      3.30 ns
            null                   25.34x  9.91x        1.00x     1.57x     10.21 ns
            boolean                24.84x  9.07x        1.00x     1.64x     11.19 ns
            empty string           17.86x 13.46x        1.00x     1.48x     14.73 ns
            fixed-point float      37.62x 10.89x        1.00x     5.67x     15.74 ns
            scientific float       29.58x 13.58x        1.00x    10.44x     26.50 ns
            minimum float          32.47x 19.32x        1.00x    16.65x     31.65 ns
            maximum float          94.81x 79.43x        1.00x    77.20x     27.57 ns
            32-bit (+) integer     25.50x 10.46x        1.00x     4.29x     15.66 ns
            32-bit (-) integer     23.98x  9.80x        1.00x     4.14x     16.71 ns
            64-bit (+) integer     17.99x  7.77x        1.00x     4.48x     22.86 ns
            64-bit (-) integer     17.89x  7.70x        1.00x     4.44x     23.08 ns
            >64-bit (+) integer     4.26x  1.91x        1.00x     1.35x    100.84 ns
            >64-bit (-) integer     4.28x  1.91x        1.00x     1.37x    101.18 ns
            empty list             32.47x  7.14x        1.01x     1.00x     22.97 ns
            non-empty list         39.32x  6.77x        1.00x     1.11x     32.75 ns
            empty dictionary       36.58x  7.28x        1.00x     1.34x     22.54 ns
            non-empty dictionary   39.62x  8.48x        1.00x     1.29x     50.09 ns
            ====================== ====== ====== ============ ========= ============

Decoding JSON
-------------

.. tab:: Python 3.15.2

    .. tabularcolumns:: \Y{.230}*{2}{>{\raggedleft}\Y{.125}}>{\raggedleft}\Y{.145}*{3}{>{\raggedleft\arraybackslash}\Y{.125}}
    .. table::
        :class: longtable r2 r3 r4 r5 r6 r7

        ====================== ====== ====== ============ ============== ============ ============
        case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
        ====================== ====== ====== ============ ============== ============ ============
        outer space            38.06x 10.33x        1.00x          5.91x       10.62x      0.10 ns
        inner space             7.14x  9.51x        1.00x          4.78x        6.45x      0.10 ns
        7-bit character         3.73x  1.85x        1.06x          1.00x        2.01x      0.50 ns
        8-bit character         2.11x  1.52x        1.00x          1.58x        1.69x      1.64 ns
        11-bit character        2.75x  2.13x        1.00x          1.75x        1.86x      1.52 ns
        16-bit character        2.41x  1.96x        1.00x          1.62x        1.67x      2.23 ns
        21-bit character        1.86x  1.65x        1.00x          1.25x        1.14x      3.89 ns
        7-in-16-bit character   4.80x  3.57x        1.00x          1.42x        2.29x      0.67 ns
        7-in-32-bit character   2.41x  1.81x        1.35x          1.43x        1.00x      1.58 ns
        11-in-32-bit character  3.33x  2.74x        1.00x          1.96x        1.84x      1.68 ns
        16-in-32-bit character  3.17x  2.63x        1.00x          1.79x        1.66x      2.34 ns
        utf-8-sig character     3.45x  1.70x        1.00x          1.35x        2.24x      0.54 ns
        utf-16le character      1.55x  1.00x        1.99x          2.74x        2.75x      1.74 ns
        utf-16be character      1.51x  1.00x        1.95x          2.59x        2.61x      1.90 ns
        utf-32le character      1.27x  1.00x        2.52x          2.86x        2.64x      3.52 ns
        utf-32be character      1.23x  1.00x        2.27x          2.60x        2.42x      4.08 ns
        double quote escape     6.05x  4.34x        1.00x          5.17x        2.67x      1.20 ns
        backslash escape        5.97x  4.28x        1.00x          5.06x        2.69x      1.22 ns
        character escape        6.21x  4.56x        1.00x          5.11x        2.89x      1.21 ns
        7-bit escape            4.21x  3.88x        1.00x          3.55x        2.08x      3.38 ns
        8-bit escape            3.61x  3.34x        1.00x          3.65x        2.17x      3.91 ns
        11-bit escape           3.38x  3.02x        1.00x          3.11x        1.84x      4.63 ns
        16-bit escape           3.12x  2.97x        1.00x          3.38x        1.74x      4.77 ns
        21-bit escape           2.91x  2.67x        1.00x          2.81x        1.70x      8.97 ns
        null                    2.80x  3.58x        1.00x          1.59x        2.37x      7.60 ns
        boolean                 2.76x  4.55x        1.00x          1.54x        1.94x      8.08 ns
        empty string            2.23x  2.68x        1.00x          1.35x        1.13x     13.83 ns
        fixed-point float       2.60x  2.08x        1.16x          1.18x        1.00x     39.29 ns
        scientific float        2.66x  2.22x        1.09x          1.15x        1.00x     41.37 ns
        minimum float           8.61x  8.19x        1.00x          1.11x        1.10x     47.57 ns
        <minimum float         12.28x 11.89x        1.00x          1.08x        1.07x     47.54 ns
        maximum float           7.81x  7.62x        1.00x [#a3]_ 179.01x        1.28x     56.60 ns
        >maximum float          1.03x  1.00x [#a4]_ 1.02x     [#a5]_ DNF   [#a5]_ DNF    667.91 ns
        32-bit (+) integer      5.86x  3.25x        1.39x          1.60x        1.00x     10.89 ns
        32-bit (-) integer      4.53x  2.52x        1.00x          1.18x        1.11x     15.18 ns
        64-bit (+) integer      2.36x  1.52x        1.00x          1.08x        1.06x     50.14 ns
        64-bit (-) integer      2.42x  1.52x        1.00x          1.10x        1.09x     50.42 ns
        >64-bit (+) integer     1.43x  1.14x        1.00x          1.24x [#a6]_ 0.64x    112.55 ns
        >64-bit (-) integer     1.46x  1.17x        1.00x          1.23x [#a6]_ 0.65x    111.17 ns
        empty list              1.24x  1.31x        1.02x          1.10x        1.00x     61.84 ns
        empty dictionary        1.10x  1.27x        1.03x          1.13x        1.00x     65.85 ns
        ====================== ====== ====== ============ ============== ============ ============

.. only:: not latex

    .. tab:: Python 3.14.8

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            31.84x  9.43x        1.00x          5.28x        8.01x      0.11 ns
            inner space            12.86x 10.45x        1.00x          5.22x        7.00x      0.10 ns
            7-bit character         3.80x  1.86x        1.06x          1.00x        2.05x      0.50 ns
            8-bit character         2.09x  1.51x        1.00x          1.56x        1.67x      1.66 ns
            11-bit character        3.25x  2.45x        1.00x          2.11x        1.88x      1.52 ns
            16-bit character        3.12x  2.58x        1.00x          2.17x        2.10x      2.10 ns
            21-bit character        2.18x  1.80x        1.00x          1.41x        1.18x      3.76 ns
            7-in-16-bit character   5.33x  3.57x        1.00x          1.44x        2.27x      0.68 ns
            7-in-32-bit character   4.26x  2.87x        1.00x          1.21x        1.59x      1.01 ns
            11-in-32-bit character  6.64x  3.80x        1.00x          2.84x        2.58x      1.54 ns
            16-in-32-bit character  4.27x  3.09x        1.00x          2.25x        1.73x      2.30 ns
            utf-8-sig character     3.51x  1.73x        1.00x          1.40x        2.33x      0.54 ns
            utf-16le character      1.68x  1.00x        1.99x          2.99x        2.74x      1.75 ns
            utf-16be character      1.68x  1.00x        2.03x          2.89x        2.66x      1.85 ns
            utf-32le character      1.31x  1.00x        2.04x          2.50x        2.19x      4.49 ns
            utf-32be character      1.36x  1.00x        2.16x          2.64x        2.34x      4.01 ns
            double quote escape     6.86x  4.77x        1.00x          5.00x        2.37x      1.24 ns
            backslash escape        7.06x  4.84x        1.00x          5.09x        2.45x      1.22 ns
            character escape        6.53x  4.83x        1.00x          5.11x        2.40x      1.23 ns
            7-bit escape            4.86x  4.12x        1.00x          3.56x        2.11x      3.38 ns
            8-bit escape            4.10x  3.61x        1.00x          3.60x        2.10x      4.00 ns
            11-bit escape           3.51x  3.09x        1.00x          3.22x        1.80x      4.75 ns
            16-bit escape           3.55x  3.02x        1.00x          3.65x        1.75x      4.71 ns
            21-bit escape           3.26x  2.85x        1.00x          2.85x        1.68x      8.95 ns
            null                    2.75x  3.30x        1.00x          1.62x        1.86x      7.78 ns
            boolean                 2.55x  3.32x        1.00x          1.62x        1.92x      8.20 ns
            empty string            3.58x  3.03x        1.00x          1.42x        1.19x     13.02 ns
            fixed-point float       2.58x  2.08x        1.17x          1.18x        1.00x     39.24 ns
            scientific float        2.62x  2.15x        1.08x          1.09x        1.00x     42.64 ns
            minimum float           9.87x  9.34x        1.00x          1.09x        1.11x     48.01 ns
            <minimum float         14.52x 14.02x        1.00x          1.07x        1.07x     47.98 ns
            maximum float           8.92x  8.46x        1.00x [#b3]_ 170.40x        1.29x     56.03 ns
            >maximum float          1.02x  1.00x [#b4]_ 1.02x     [#b5]_ DNF   [#b5]_ DNF    752.25 ns
            32-bit (+) integer      5.58x  3.18x        1.36x          1.73x        1.00x     11.38 ns
            32-bit (-) integer      4.27x  2.39x        1.00x          1.26x        1.05x     15.52 ns
            64-bit (+) integer      2.31x  1.57x        1.00x          1.14x        1.18x     47.64 ns
            64-bit (-) integer      2.15x  1.38x        1.00x          1.12x        1.05x     54.71 ns
            >64-bit (+) integer     1.22x  1.14x        1.00x          1.28x [#b6]_ 0.51x    121.78 ns
            >64-bit (-) integer     1.38x  1.16x        1.00x          1.29x [#b6]_ 0.65x    112.24 ns
            empty list              1.25x  1.26x        1.00x          1.11x        1.00x     62.61 ns
            empty dictionary        1.22x  1.26x        1.02x          1.11x        1.00x     65.08 ns
            ====================== ====== ====== ============ ============== ============ ============

    .. tab:: Python 3.13.16

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            34.15x 11.08x        1.00x          6.28x        9.67x      0.10 ns
            inner space             8.05x 10.16x        1.00x          8.20x        7.28x      0.10 ns
            7-bit character         3.76x  2.77x        1.05x          1.00x        2.01x      0.50 ns
            8-bit character         2.26x  1.97x        1.00x          1.61x        1.75x      1.64 ns
            11-bit character        2.61x  2.29x        1.00x          1.79x        1.94x      1.52 ns
            16-bit character        2.27x  2.39x        1.00x          1.97x        1.74x      2.38 ns
            21-bit character        2.10x  1.85x        1.00x          1.58x        1.15x      3.89 ns
            7-in-16-bit character   3.73x  3.13x        1.00x          1.38x        1.97x      0.74 ns
            7-in-32-bit character   2.98x  2.03x        1.89x          1.00x        1.35x      1.18 ns
            11-in-32-bit character  3.49x  3.00x        1.00x          2.87x        1.97x      1.54 ns
            16-in-32-bit character  3.13x  2.69x        1.00x          2.48x        1.80x      2.19 ns
            utf-8-sig character     3.47x  2.58x        1.00x          1.36x        2.24x      0.54 ns
            utf-16le character      1.28x  1.00x        2.04x          2.77x        2.80x      1.74 ns
            utf-16be character      1.26x  1.00x        1.91x          2.58x        2.60x      1.95 ns
            utf-32le character      1.25x  1.00x        2.86x          3.50x        2.96x      3.44 ns
            utf-32be character      1.27x  1.00x        2.89x          3.72x        3.13x      3.18 ns
            double quote escape     6.19x  5.18x        1.00x          5.11x        2.49x      1.20 ns
            backslash escape        5.89x  4.76x        1.00x          4.91x        2.40x      1.26 ns
            character escape        5.37x  4.95x        1.00x          5.09x        2.66x      1.22 ns
            7-bit escape            3.63x  3.43x        1.00x          3.06x        1.74x      3.89 ns
            8-bit escape            2.46x  3.94x        1.00x          2.57x        1.36x      5.94 ns
            11-bit escape           3.61x  3.57x        1.00x          3.14x        1.68x      4.74 ns
            16-bit escape           2.37x  2.30x        1.00x          2.69x        1.46x      5.98 ns
            21-bit escape           2.58x  2.42x        1.00x          2.42x        1.62x      9.94 ns
            null                    2.39x  2.56x        1.00x          1.25x        1.61x      9.44 ns
            boolean                 2.41x  2.67x        1.00x          1.25x        1.65x      9.47 ns
            empty string            2.28x  2.37x        1.00x          1.26x        1.07x     14.53 ns
            fixed-point float       2.47x  2.05x        1.15x          1.19x        1.00x     37.96 ns
            scientific float        2.43x  2.14x        1.03x          1.04x        1.00x     42.68 ns
            minimum float           8.90x  8.55x        1.00x          1.09x        1.14x     46.20 ns
            <minimum float         13.03x 12.48x        1.00x          1.08x        1.10x     45.73 ns
            maximum float           8.38x  8.21x        1.00x [#c3]_ 181.78x        1.40x     52.40 ns
            >maximum float          1.04x  1.00x [#c4]_ 1.01x     [#c5]_ DNF   [#c5]_ DNF    651.09 ns
            32-bit (+) integer      5.83x  2.90x        1.31x          1.56x        1.00x     11.32 ns
            32-bit (-) integer      4.74x  2.48x        1.00x          1.25x        1.12x     14.80 ns
            64-bit (+) integer      2.22x  1.51x        1.00x          1.08x        1.07x     48.76 ns
            64-bit (-) integer      2.25x  1.56x        1.00x          1.14x        1.09x     49.14 ns
            >64-bit (+) integer     1.31x  1.10x        1.00x          1.17x [#c6]_ 0.64x    115.80 ns
            >64-bit (-) integer     1.34x  1.13x        1.00x          1.18x [#c6]_ 0.63x    113.41 ns
            empty list              1.18x  1.27x        1.01x          1.07x        1.00x     63.16 ns
            empty dictionary        1.20x  1.24x        1.04x          1.10x        1.00x     63.13 ns
            ====================== ====== ====== ============ ============== ============ ============

    .. tab:: Python 3.12.15

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            28.73x  9.55x        1.00x          5.72x        8.78x      0.10 ns
            inner space            11.94x  9.53x        1.00x          7.61x        6.88x      0.10 ns
            7-bit character         3.66x  2.69x        1.08x          1.00x        2.03x      0.49 ns
            8-bit character         2.39x  2.10x        1.00x          1.75x        1.68x      1.65 ns
            11-bit character        2.65x  1.91x        1.00x          1.43x        1.77x      1.62 ns
            16-bit character        2.70x  2.20x        1.00x          2.12x        1.85x      2.32 ns
            21-bit character        2.29x  1.89x        1.00x          1.51x        1.18x      3.78 ns
            7-in-16-bit character   4.95x  3.23x        1.00x          1.48x        2.05x      0.70 ns
            7-in-32-bit character   3.42x  1.97x        1.52x          1.00x        1.33x      1.27 ns
            11-in-32-bit character  3.66x  2.53x        1.00x          2.47x        1.88x      1.62 ns
            16-in-32-bit character  3.65x  2.81x        1.00x          2.47x        1.75x      2.28 ns
            utf-8-sig character     3.51x  2.67x        1.00x          1.40x        2.26x      0.54 ns
            utf-16le character      1.68x  1.00x        2.48x          2.87x        3.08x      1.78 ns
            utf-16be character      1.56x  1.00x        2.11x          2.55x        2.74x      2.13 ns
            utf-32le character      1.59x  1.00x        2.70x          3.36x        2.91x      3.31 ns
            utf-32be character      1.53x  1.00x        2.54x          3.07x        2.66x      3.77 ns
            double quote escape     5.24x  4.81x        1.00x          5.06x        2.45x      1.20 ns
            backslash escape        5.24x  4.79x        1.00x          5.15x        2.49x      1.21 ns
            character escape        5.82x  4.77x        1.00x          5.34x        2.63x      1.21 ns
            7-bit escape            2.82x  3.28x        1.00x          3.04x        1.66x      3.88 ns
            8-bit escape            2.24x  2.64x        1.00x          3.08x        1.60x      4.84 ns
            11-bit escape           2.39x  2.83x        1.00x          3.01x        1.65x      4.77 ns
            16-bit escape           1.97x  2.27x        1.00x          2.82x        1.48x      5.93 ns
            21-bit escape           2.38x  2.44x        1.00x          2.49x        1.74x      9.66 ns
            null                    2.14x  2.73x        1.00x          1.21x        1.66x      9.17 ns
            boolean                 2.56x  3.02x        1.00x          1.34x        1.66x      9.17 ns
            empty string            2.23x  2.52x        1.00x          1.27x        1.13x     13.67 ns
            fixed-point float       2.58x  2.09x        1.15x          1.16x        1.00x     38.03 ns
            scientific float        2.67x  2.21x        1.04x          1.11x        1.00x     41.69 ns
            minimum float           8.86x  8.55x        1.00x          1.10x        1.11x     46.29 ns
            <minimum float         13.30x 12.93x        1.00x          1.15x        1.11x     45.10 ns
            maximum float           8.35x  8.24x        1.00x [#d3]_ 181.12x        1.40x     52.76 ns
            >maximum float          1.01x  1.00x [#d4]_ 1.03x     [#d5]_ DNF   [#d5]_ DNF    664.31 ns
            32-bit (+) integer      6.17x  3.10x        1.36x          1.64x        1.00x     10.80 ns
            32-bit (-) integer      4.81x  2.61x        1.00x          1.16x        1.10x     14.71 ns
            64-bit (+) integer      2.26x  1.53x        1.00x          1.07x        1.08x     48.97 ns
            64-bit (-) integer      2.37x  1.55x        1.00x          1.08x        1.09x     49.16 ns
            >64-bit (+) integer     1.37x  1.09x        1.00x          1.18x [#d6]_ 0.64x    113.97 ns
            >64-bit (-) integer     1.40x  1.13x        1.00x          1.20x [#d6]_ 0.66x    110.84 ns
            empty list              1.23x  1.28x        1.02x          1.10x        1.00x     62.43 ns
            empty dictionary        1.25x  1.29x        1.04x          1.15x        1.00x     62.20 ns
            ====================== ====== ====== ============ ============== ============ ============

    .. tab:: Python 3.11.17

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            34.22x  8.84x        1.00x          5.38x        8.31x      0.10 ns
            inner space             7.06x  9.60x        1.00x          7.68x        6.87x      0.10 ns
            7-bit character         3.60x  2.65x        1.05x          1.00x        2.03x      0.50 ns
            8-bit character         2.12x  1.82x        1.00x          1.46x        1.71x      1.64 ns
            11-bit character        2.89x  2.15x        1.00x          1.64x        1.91x      1.51 ns
            16-bit character        2.51x  2.04x        1.00x          1.82x        1.84x      2.14 ns
            21-bit character        1.94x  1.51x        1.00x          1.49x        1.18x      3.89 ns
            7-in-16-bit character   4.44x  3.09x        1.00x          1.46x        2.01x      0.72 ns
            7-in-32-bit character   2.04x  1.21x        1.06x          1.18x        1.00x      1.98 ns
            11-in-32-bit character  3.48x  2.50x        1.00x          2.48x        1.83x      1.66 ns
            16-in-32-bit character  3.35x  2.59x        1.00x          2.25x        1.84x      2.19 ns
            utf-8-sig character     3.05x  2.32x        1.00x          1.17x        1.86x      0.66 ns
            utf-16le character      1.34x  1.00x        1.62x          2.11x        2.20x      2.34 ns
            utf-16be character      1.47x  1.00x        2.06x          2.50x        2.63x      2.06 ns
            utf-32le character      1.37x  1.00x        2.36x          2.85x        2.51x      4.37 ns
            utf-32be character      1.37x  1.00x        2.32x          2.80x        2.47x      4.48 ns
            double quote escape     3.85x  3.82x        1.00x          4.31x        1.92x      1.56 ns
            backslash escape        3.90x  3.85x        1.00x          4.30x        2.09x      1.55 ns
            character escape        3.79x  3.85x        1.00x          4.32x        2.08x      1.54 ns
            7-bit escape            3.90x  3.50x        1.00x          3.54x        1.81x      3.63 ns
            8-bit escape            3.10x  2.79x        1.00x          3.35x        1.65x      4.59 ns
            11-bit escape           2.90x  2.61x        1.00x          2.94x        1.45x      5.31 ns
            16-bit escape           3.02x  2.75x        1.00x          3.24x        1.72x      5.14 ns
            21-bit escape           2.57x  2.25x        1.00x          2.53x        1.47x     10.36 ns
            null                    2.35x  2.80x        1.00x          1.28x        1.84x      9.05 ns
            boolean                 2.48x  2.87x        1.00x          1.35x        1.79x      9.13 ns
            empty string            2.26x  2.44x        1.00x          1.28x        1.18x     14.12 ns
            fixed-point float       3.12x  2.09x        1.11x          1.33x        1.00x     36.89 ns
            scientific float        2.65x  2.22x        1.01x          1.14x        1.00x     38.75 ns
            minimum float          10.10x  9.66x        1.00x          1.10x        1.14x     43.03 ns
            <minimum float         15.70x 15.30x        1.00x          1.16x        1.14x     41.78 ns
            maximum float           9.35x  9.14x        1.00x [#e3]_ 193.09x        1.45x     49.39 ns
            >maximum float          1.02x  1.00x [#e4]_ 1.02x     [#e5]_ DNF   [#e5]_ DNF    723.01 ns
            32-bit (+) integer      5.43x  2.93x        1.47x          1.43x        1.00x     11.89 ns
            32-bit (-) integer      3.76x  2.08x        1.00x          1.04x        1.04x     17.56 ns
            64-bit (+) integer      2.41x  1.44x        1.00x          1.06x        1.10x     47.07 ns
            64-bit (-) integer      2.39x  1.57x        1.00x          1.09x        1.16x     47.08 ns
            >64-bit (+) integer     1.27x  1.11x        1.00x          1.17x [#e6]_ 0.56x    122.30 ns
            >64-bit (-) integer     1.30x  1.15x        1.00x          1.20x [#e6]_ 0.57x    119.68 ns
            empty list              1.27x  1.40x        1.00x          1.07x        1.01x     55.61 ns
            empty dictionary        1.22x  1.37x        1.01x          1.11x        1.00x     55.96 ns
            ====================== ====== ====== ============ ============== ============ ============

    .. tab:: Python 3.10.22

        .. table::
            :class: longtable r2 r3 r4 r5 r6 r7

            ====================== ====== ====== ============ ============== ============ ============
            case                     json jsonyx fastsimdjson        msgspec       orjson fastest time
            ====================== ====== ====== ============ ============== ============ ============
            outer space            44.74x 14.66x        1.00x          5.87x        8.92x      0.10 ns
            inner space            14.19x 14.33x        1.00x          7.59x        6.84x      0.10 ns
            7-bit character         3.12x  2.64x        1.07x          1.00x        2.02x      0.50 ns
            8-bit character         1.95x  1.81x        1.00x          1.47x        1.69x      1.65 ns
            11-bit character        2.63x  2.11x        1.00x          1.61x        1.90x      1.53 ns
            16-bit character        2.46x  2.12x        1.00x          1.90x        1.80x      2.17 ns
            21-bit character        1.86x  1.57x        1.00x          1.54x        1.19x      3.78 ns
            7-in-16-bit character   4.26x  3.21x        1.00x          1.64x        2.65x      0.69 ns
            7-in-32-bit character   3.72x  2.50x        1.00x          1.08x        1.84x      1.10 ns
            11-in-32-bit character  2.85x  2.54x        1.00x          1.68x        1.55x      1.97 ns
            16-in-32-bit character  3.12x  2.74x        1.00x          2.27x        1.77x      2.28 ns
            utf-8-sig character     3.05x  2.60x        1.00x          1.38x        2.26x      0.54 ns
            utf-16le character      1.41x  1.00x        2.12x          2.75x        2.89x      1.75 ns
            utf-16be character      1.39x  1.00x        1.98x          2.52x        2.64x      2.02 ns
            utf-32le character      1.30x  1.00x        2.41x          2.90x        2.56x      4.25 ns
            utf-32be character      1.24x  1.00x        2.31x          2.80x        2.46x      4.42 ns
            double quote escape     5.09x  4.03x        1.00x          4.02x        1.90x      1.55 ns
            backslash escape        5.02x  3.96x        1.00x          3.92x        2.03x      1.57 ns
            character escape        5.08x  4.00x        1.00x          4.01x        2.09x      1.56 ns
            7-bit escape            4.13x  3.76x        1.00x          3.47x        1.79x      3.65 ns
            8-bit escape            3.20x  2.94x        1.00x          3.23x        1.62x      4.68 ns
            11-bit escape           2.90x  2.72x        1.00x          2.86x        1.45x      5.30 ns
            16-bit escape           2.93x  2.78x        1.00x          3.13x        1.70x      5.22 ns
            21-bit escape           2.52x  2.33x        1.00x          2.54x        1.45x     10.39 ns
            null                    2.16x  2.60x        1.00x          1.30x        1.79x      9.22 ns
            boolean                 2.17x  2.65x        1.00x          1.35x        1.76x      9.30 ns
            empty string            2.34x  2.75x        1.00x          1.28x        1.23x     13.21 ns
            fixed-point float       2.35x  2.05x        1.07x          1.14x        1.00x     36.03 ns
            scientific float        2.58x  2.10x        1.03x          1.22x        1.00x     36.41 ns
            minimum float           9.38x  8.91x        1.00x          1.20x        1.14x     40.85 ns
            <minimum float         13.67x 13.21x        1.00x          1.20x        1.12x     41.07 ns
            maximum float           8.41x  7.55x        1.00x [#f3]_ 197.62x        1.44x     48.25 ns
            >maximum float          1.07x  1.00x [#f4]_ 1.07x     [#f5]_ DNF   [#f5]_ DNF    592.53 ns
            32-bit (+) integer      5.35x  2.73x        1.35x          1.55x        1.00x     11.77 ns
            32-bit (-) integer      4.00x  2.22x        1.00x          1.21x        1.11x     15.82 ns
            64-bit (+) integer      2.40x  1.50x        1.00x          1.08x        1.15x     44.20 ns
            64-bit (-) integer      2.46x  1.53x        1.00x          1.17x        1.15x     44.27 ns
            >64-bit (+) integer     1.34x  1.11x        1.00x          1.19x [#f6]_ 0.56x    118.55 ns
            >64-bit (-) integer     1.37x  1.14x        1.00x          1.19x [#f6]_ 0.57x    115.90 ns
            empty list              1.21x  1.42x        1.00x          1.07x        1.00x     55.72 ns
            empty dictionary        1.24x  1.41x        1.00x          1.07x        1.00x     53.57 ns
            ====================== ====== ====== ============ ============== ============ ============

.. warning:: The Python version of :mod:`jsonyx` is up to 98.72x slower for
    encoding, 128.92x for streaming and 81.25x for decoding, so make sure you
    have a
    `C compiler <https://wiki.python.org/moin/WindowsCompilers>`_ installed on
    Windows.
.. seealso:: :pypi:`floatium` and :pypi:`frepr` for enabling faster
    :class:`float` encoding.

.. rubric:: Footnotes

.. tab:: Python 3.15.2

    .. [#a1] integer exceeds 64-bit range
    .. [#a2] see :issue:`simdjson/fastpysimdjson#22`
    .. [#a3] see :issue:`msgspec/msgspec#1403`
    .. [#a4] overflow, reparsed with :mod:`json`
    .. [#a5] overflow
    .. [#a6] converted to a float

.. only:: not latex

    .. tab:: Python 3.14.8

        .. [#b1] integer exceeds 64-bit range
        .. [#b2] see :issue:`simdjson/fastpysimdjson#22`
        .. [#b3] see :issue:`msgspec/msgspec#1403`
        .. [#b4] overflow, reparsed with :mod:`json`
        .. [#b5] overflow
        .. [#b6] converted to a float

    .. tab:: Python 3.13.16

        .. [#c1] integer exceeds 64-bit range
        .. [#c2] see :issue:`simdjson/fastpysimdjson#22`
        .. [#c3] see :issue:`msgspec/msgspec#1403`
        .. [#c4] overflow, reparsed with :mod:`json`
        .. [#c5] overflow
        .. [#c6] converted to a float

    .. tab:: Python 3.12.15

        .. [#d1] integer exceeds 64-bit range
        .. [#d2] see :issue:`simdjson/fastpysimdjson#22`
        .. [#d3] see :issue:`msgspec/msgspec#1403`
        .. [#d4] overflow, reparsed with :mod:`json`
        .. [#d5] overflow
        .. [#d6] converted to a float

    .. tab:: Python 3.11.17

        .. [#e1] integer exceeds 64-bit range
        .. [#e2] see :issue:`simdjson/fastpysimdjson#22`
        .. [#e3] see :issue:`msgspec/msgspec#1403`
        .. [#e4] overflow, reparsed with :mod:`json`
        .. [#e5] overflow
        .. [#e6] converted to a float

    .. tab:: Python 3.10.22

        .. [#f1] integer exceeds 64-bit range
        .. [#f2] see :issue:`simdjson/fastpysimdjson#22`
        .. [#f3] see :issue:`msgspec/msgspec#1403`
        .. [#f4] overflow, reparsed with :mod:`json`
        .. [#f5] overflow
        .. [#f6] converted to a float