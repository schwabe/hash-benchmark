set(CMAKE_C_STANDARD 11)
cmake_minimum_required(VERSION 3.14)
set(CMAKE_CONFIGURATION_TYPES "Release;Debug;ASAN")
project(hashbenchmark)

find_package(benchmark REQUIRED)
find_package(OpenSSL REQUIRED)


set(SOURCE_FILES
	bench_hash.cpp
		list.c
		list.h
		siphash.h
		siphash_openssl.c
		siphash_reference.c
		syshead.h
)

add_definitions()



add_executable(benchhash ${SOURCE_FILES})
target_link_libraries(benchhash PUBLIC OpenSSL::SSL OpenSSL::Crypto)
target_link_libraries(benchhash PUBLIC  benchmark::benchmark)

add_compile_definitions(benchhash PRIVATE ENABLE_CRYPTO_OPENSSL)