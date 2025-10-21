#include <benchmark/benchmark.h>
#include "list.h"

#include <random>
#include <array>
#include <cstddef>
#include <stdexcept>


#include "siphash.h"

#include "siphash_reference.h"

template<std::size_t len>
std::array<uint8_t, len> get_random_string() {
	std::random_device rd;
	std::uniform_int_distribution<int> dist(0, 255);
	std::array<uint8_t, len> data;
	for (uint8_t &d : data) {
		d = static_cast<uint8_t>(dist(rd) & 0xFF);
	}
	return data;
}

template<std::size_t rand_string_len>
static void BenchmarkHashOvpn(benchmark::State &state) {
	// Code before the loop is not measured
	auto rndstr = get_random_string<rand_string_len>();
	for (auto _ : state) {
		auto ret = hash_func(rndstr.data(), rndstr.size(), 0x712371);
		benchmark::DoNotOptimize(ret);
	}
}

template<std::size_t rand_string_len, std::size_t cRounds, std::size_t dRounds>
static void BenchmarkHashSipHash(benchmark::State &state) {
	// Code before the loop is not measured
	auto rndstr = get_random_string<rand_string_len>();
	auto key = get_random_string<16>();
	std::array<uint8_t, 8> out = {};

	for (auto _ : state) {
		memset(out.data(), 0, out.size());
		benchmark::DoNotOptimize(out);

		auto ret = siphash_reference<cRounds, dRounds>(rndstr.data(),
		                                               rndstr.size(),
		                                               key.data(),
		                                               out.data(),
		                                               out.size());


		int sum = 0;
		for (int i = 0; i < out.size(); i++) {
			sum += out[i];
		}
		benchmark::DoNotOptimize(sum);
		if(sum == 0)
			throw std::runtime_error("SIPHASH ERROR");
	}
}

template<std::size_t rand_string_len>
static void BenchmarkHashSipHashOpenSSL(benchmark::State &state) {
	// Code before the loop is not measured
	auto rndstr = get_random_string<rand_string_len>();
	auto key = get_random_string<16>();

	std::array<uint8_t, 8> out;
	std::array<uint8_t, 8> out2;


	auto sip = siphash_cryptolib_init();

	for (auto _ : state) {
		auto ret = siphash_cryptolib(sip, rndstr.data(), rndstr.size(), key.data(), out.data(), out.size());
		benchmark::DoNotOptimize(ret);
/*
		ret = siphash_reference<2,4>( rndstr.data(), rndstr.size(), key.data(), out2.data(), out2.size());

		ret = memcmp(out.data(), out2.data(), out.size());
		benchmark::DoNotOptimize(ret);
		assert(ret == 0);
		*/
	}

	siphash_cryptolib_uninit(sip);
}

static void BenchmarkInsert(benchmark::State &state) {

}



BENCHMARK (BenchmarkHashOvpn<4>);
BENCHMARK (BenchmarkHashSipHash<4, 1, 3>);
BENCHMARK (BenchmarkHashSipHash<4, 2, 4>);
BENCHMARK (BenchmarkHashSipHashOpenSSL<4>);

BENCHMARK (BenchmarkHashOvpn<8>);
BENCHMARK (BenchmarkHashSipHash<8, 1, 3>);
BENCHMARK (BenchmarkHashSipHash<8, 2, 4>);
BENCHMARK (BenchmarkHashSipHashOpenSSL<8>);

BENCHMARK (BenchmarkHashOvpn<16>);
BENCHMARK (BenchmarkHashSipHash<16, 1, 3>);
BENCHMARK (BenchmarkHashSipHash<16, 2, 4>);
BENCHMARK (BenchmarkHashSipHashOpenSSL<16>);

BENCHMARK (BenchmarkHashOvpn<128>);
BENCHMARK (BenchmarkHashSipHash<128, 1, 3>);
BENCHMARK (BenchmarkHashSipHash<128, 2, 4>);
BENCHMARK (BenchmarkHashSipHashOpenSSL<128>);

BENCHMARK_MAIN();
