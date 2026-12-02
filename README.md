# AllSwap Validator DuckDB Community Extension

**allswap_validator** is a DuckDB C++ community extension that exposes SQL-native pre-flight cryptocurrency address syntax and prefix validation directly inside DuckDB analytical queries and data pipelines. Built alongside the [AllSwap Web3 Address Validator](https://allswap.io/tools/address-validator) and [AllSwap Cross-Chain Platform](https://allswap.io/), it enables data engineers, compliance analysts, and Web3 treasury teams to audit payout CSVs, Parquet exports, and blockchain ledger tables before funds are ever dispatched.

## SQL Functions

- `allswap_validate_address(chain VARCHAR, address VARCHAR) -> BOOLEAN`

Supported chain identifiers include EVM networks (`ETH`, `ARB`, `OP`, `BASE`, `BSC`, `MATIC`, `AVAX`), Bitcoin (`BTC` Legacy and Bech32), Solana (`SOL`), Ripple (`XRP`), Stellar (`XLM`), TRON (`TRX`), and TON (`TON`).

## Example Queries

```sql
INSTALL allswap_validator FROM community;
LOAD allswap_validator;

SELECT
  tx_id,
  chain,
  recipient_address,
  allswap_validate_address(chain, recipient_address) AS is_valid_address
FROM payout_batch;
```

## Ecosystem & Links

- Live Web Address & Memo Validator (46+ chains): [https://allswap.io/tools/address-validator](https://allswap.io/tools/address-validator)
- AllSwap Platform: [https://allswap.io/](https://allswap.io/)
- Multi-Language Reference Implementations: [https://github.com/mh185/multichain-memo-address-validator](https://github.com/mh185/multichain-memo-address-validator)
- Official X / Updates: [https://x.com/allswapio](https://x.com/allswapio)

## License

MIT License — see [LICENSE](LICENSE).
