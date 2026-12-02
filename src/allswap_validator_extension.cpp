#define DUCKDB_EXTENSION_MAIN

#include "duckdb.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/function/scalar_function.hpp"
#include <algorithm>
#include <cctype>
#include <string>

namespace duckdb {

static bool IsHexRange(const string &s, idx_t start, idx_t len) {
	if (s.size() != start + len) return false;
	for (idx_t i = start; i < s.size(); i++) {
		if (!std::isxdigit(static_cast<unsigned char>(s[i]))) return false;
	}
	return true;
}

static bool IsBase58Str(const string &s) {
	static const string alphabet = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
	if (s.empty()) return false;
	for (char c : s) {
		if (alphabet.find(c) == string::npos) return false;
	}
	return true;
}

static bool ValidateAddressInternal(const string &chain_in, const string &addr) {
	string chain = chain_in;
	std::transform(chain.begin(), chain.end(), chain.begin(), ::toupper);
	if (chain == "ETH" || chain == "ARB" || chain == "OP" || chain == "BASE" || chain == "BSC" || chain == "MATIC" || chain == "AVAX") {
		return addr.size() == 42 && addr[0] == '0' && (addr[1] == 'x' || addr[1] == 'X') && IsHexRange(addr, 2, 40);
	}
	if (chain == "BTC") {
		bool bech32 = addr.rfind("bc1", 0) == 0 && addr.size() >= 42 && addr.size() <= 62;
		bool legacy = !addr.empty() && (addr[0] == '1' || addr[0] == '3') && addr.size() >= 26 && addr.size() <= 35 && IsBase58Str(addr);
		return bech32 || legacy;
	}
	if (chain == "SOL") {
		return addr.size() >= 32 && addr.size() <= 44 && IsBase58Str(addr);
	}
	if (chain == "XRP") {
		return !addr.empty() && addr[0] == 'r' && addr.size() >= 25 && addr.size() <= 35 && IsBase58Str(addr);
	}
	if (chain == "XLM") {
		return addr.size() == 56 && addr[0] == 'G';
	}
	if (chain == "TRX") {
		return addr.size() == 34 && addr[0] == 'T' && IsBase58Str(addr);
	}
	if (chain == "TON") {
		return (addr.rfind("EQ", 0) == 0 || addr.rfind("UQ", 0) == 0) && addr.size() == 48;
	}
	return false;
}

static void AllswapValidateScalarFun(DataChunk &args, ExpressionState &state, Vector &result) {
	auto &chain_vec = args.data[0];
	auto &addr_vec = args.data[1];
	BinaryExecutor::Execute<string_t, string_t, bool>(
	    chain_vec, addr_vec, result, args.size(),
	    [&](string_t chain, string_t addr) {
		    return ValidateAddressInternal(chain.GetString(), addr.GetString());
	    });
}

static void LoadInternal(ExtensionLoader &loader) {
	auto fn = ScalarFunction("allswap_validate_address", {LogicalType::VARCHAR, LogicalType::VARCHAR},
	                         LogicalType::BOOLEAN, AllswapValidateScalarFun);
	loader.RegisterFunction(fn);
}

class AllswapValidatorExtension : public Extension {
public:
	void Load(ExtensionLoader &loader) override {
		LoadInternal(loader);
	}
	std::string Name() override {
		return "allswap_validator";
	}
};

} // namespace duckdb

extern "C" {
DUCKDB_CPP_EXTENSION_ENTRY(allswap_validator, loader) {
	duckdb::LoadInternal(loader);
}
}
