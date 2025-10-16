# hash-benchmark

# Overview
- Small C/C++ thrown together project to benchmark and compare hash implementations

## Algorithms
- siphash reference implementation
- OpenVPN custom hash function (based on https://burtleburtle.net/bob/hash/evahash.html)
- OpenSSL siphash, also based on reference implementation

## Requirements
- OpenSSL
- Google Benchmark (https://github.com/google/benchmark)

- Ubuntu:

      sudo apt install libssl-dev libbenchmark-dev
- macOS

      brew install google-benchmark openssl 


## Results
All tests are built with the default Release cmake profile and have not been thouroughly 
double checked. This is only meant to give a rough estimate.

### Macbook with M1 Max

     ---------------------------------------------------------------------------
     Benchmark                                 Time             CPU   Iterations
     ---------------------------------------------------------------------------
     BenchmarkHashOvpn<4>                   3.50 ns         3.49 ns    200807245
     BenchmarkHashSipHash<4>                8.75 ns         8.73 ns     79900467
     BenchmarkHashSipHashOpenSSL<4>          174 ns          173 ns      4038027
     BenchmarkHashOvpn<8>                   3.93 ns         3.92 ns    178242226
     BenchmarkHashSipHash<8>                11.4 ns         11.4 ns     61469831
     BenchmarkHashSipHashOpenSSL<8>          171 ns          169 ns      3982636
     BenchmarkHashOvpn<16>                  7.47 ns         7.45 ns     93328356
     BenchmarkHashSipHash<16>               14.5 ns         14.5 ns     48521145
     BenchmarkHashSipHashOpenSSL<16>         170 ns          169 ns      4149993
     BenchmarkHashOvpn<128>                 79.4 ns         79.2 ns      8823900
     BenchmarkHashSipHash<128>              75.3 ns         75.1 ns      9336570
     BenchmarkHashSipHashOpenSSL<128>        219 ns          219 ns      3197807

### AMD RYZEN AI MAX+ 395 w/ Radeon 8060S (Zen5 based APU)
  
    ---------------------------------------------------------------------------
    Benchmark                                 Time             CPU   Iterations
    ---------------------------------------------------------------------------
    BenchmarkHashOvpn<4>                   2.55 ns         2.55 ns    258377076
    BenchmarkHashSipHash<4>                6.25 ns         6.25 ns    112080476
    BenchmarkHashSipHashOpenSSL<4>         83.6 ns         83.6 ns      8371114
    BenchmarkHashOvpn<8>                   2.95 ns         2.95 ns    237145401
    BenchmarkHashSipHash<8>                7.19 ns         7.19 ns     97520051
    BenchmarkHashSipHashOpenSSL<8>         86.6 ns         86.5 ns      8291816
    BenchmarkHashOvpn<16>                  6.06 ns         6.05 ns    115958162
    BenchmarkHashSipHash<16>               8.98 ns         8.98 ns     77739362
    BenchmarkHashSipHashOpenSSL<16>        87.4 ns         87.4 ns      8026133
    BenchmarkHashOvpn<128>                 41.8 ns         41.8 ns     16732478
    BenchmarkHashSipHash<128>              34.2 ns         34.2 ns     20476934
    BenchmarkHashSipHashOpenSSL<128>        113 ns          113 ns      6222728

### AMD Ryzen Threadripper 3970X (Zen2)

    ---------------------------------------------------------------------------
    Benchmark                                 Time             CPU   Iterations
    ---------------------------------------------------------------------------
    BenchmarkHashOvpn<4>                   5.08 ns         5.08 ns    135815181
    BenchmarkHashSipHash<4>                11.0 ns         11.0 ns     63627802
    BenchmarkHashSipHashOpenSSL<4>          221 ns          221 ns      3148083
    BenchmarkHashOvpn<8>                   5.31 ns         5.31 ns    131297214
    BenchmarkHashSipHash<8>                14.0 ns         14.0 ns     53413637
    BenchmarkHashSipHashOpenSSL<8>          228 ns          228 ns      2937000
    BenchmarkHashOvpn<16>                  8.52 ns         8.52 ns     77908905
    BenchmarkHashSipHash<16>               15.6 ns         15.6 ns     47262964
    BenchmarkHashSipHashOpenSSL<16>         231 ns          231 ns      3198195
    BenchmarkHashOvpn<128>                 50.5 ns         50.5 ns     13469915
    BenchmarkHashSipHash<128>              55.8 ns         55.8 ns     12788148
    BenchmarkHashSipHashOpenSSL<128>        291 ns          291 ns      2689690                                           

### Raspberry Pi 5 Model B Rev 1.0

    ---------------------------------------------------------------------------
    Benchmark                                 Time             CPU   Iterations
    ---------------------------------------------------------------------------
    BenchmarkHashOvpn<4>                   8.12 ns         8.12 ns     85965302
    BenchmarkHashSipHash<4>                17.9 ns         17.9 ns     39201647
    BenchmarkHashSipHashOpenSSL<4>          348 ns          348 ns      2013130
    BenchmarkHashOvpn<8>                   9.65 ns         9.65 ns     72548940
    BenchmarkHashSipHash<8>                21.2 ns         21.2 ns     32994618
    BenchmarkHashSipHashOpenSSL<8>          341 ns          341 ns      2052426
    BenchmarkHashOvpn<16>                  18.2 ns         18.2 ns     38405899
    BenchmarkHashSipHash<16>               25.8 ns         25.8 ns     27083803
    BenchmarkHashSipHashOpenSSL<16>         346 ns          346 ns      2021321
    BenchmarkHashOvpn<128>                  112 ns          112 ns      6272036
    BenchmarkHashSipHash<128>              88.8 ns         88.8 ns      7881819
    BenchmarkHashSipHashOpenSSL<128>        403 ns          403 ns      1738068

### Intel(R) Xeon(R) Gold 6154 CPU @ 3.00GHz

    ---------------------------------------------------------------------------
    Benchmark                                 Time             CPU   Iterations
    ---------------------------------------------------------------------------
    BenchmarkHashOvpn<4>                   5.52 ns         5.51 ns    126546031
    BenchmarkHashSipHash<4>                12.2 ns         12.2 ns     57623892
    BenchmarkHashSipHashOpenSSL<4>          208 ns          208 ns      3373988
    BenchmarkHashOvpn<8>                   6.37 ns         6.37 ns    109906353
    BenchmarkHashSipHash<8>                14.5 ns         14.5 ns     48403278
    BenchmarkHashSipHashOpenSSL<8>          208 ns          208 ns      3372875
    BenchmarkHashOvpn<16>                  13.7 ns         13.7 ns     51079828
    BenchmarkHashSipHash<16>               17.7 ns         17.7 ns     39553580
    BenchmarkHashSipHashOpenSSL<16>         210 ns          210 ns      3331203
    BenchmarkHashOvpn<128>                 73.6 ns         73.5 ns      9498106
    BenchmarkHashSipHash<128>              65.6 ns         65.6 ns     10663509
    BenchmarkHashSipHashOpenSSL<128>        258 ns          258 ns      2715104

### 13th Gen Intel(R) Core(TM) i9-13900K (Windows)

    ---------------------------------------------------------------------------
    Benchmark                                 Time             CPU   Iterations
    ---------------------------------------------------------------------------
    BenchmarkHashOvpn<4>                   3.08 ns         3.11 ns    235789474
    BenchmarkHashSipHash<4>                9.01 ns         9.00 ns     74666667
    BenchmarkHashSipHashOpenSSL<4>          210 ns          205 ns      3200000
    BenchmarkHashOvpn<8>                   3.37 ns         3.30 ns    203636364
    BenchmarkHashSipHash<8>                12.0 ns         11.7 ns     56000000
    BenchmarkHashSipHashOpenSSL<8>          212 ns          213 ns      3446154
    BenchmarkHashOvpn<16>                  7.54 ns         7.53 ns    112000000
    BenchmarkHashSipHash<16>               14.5 ns         14.0 ns     44800000
    BenchmarkHashSipHashOpenSSL<16>         210 ns          213 ns      3446154
    BenchmarkHashOvpn<128>                 54.2 ns         51.6 ns     11200000
    BenchmarkHashSipHash<128>              51.8 ns         51.6 ns     10000000
    BenchmarkHashSipHashOpenSSL<128>        247 ns          251 ns      2986667