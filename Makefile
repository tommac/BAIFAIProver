P = target/release/baifaiprover
BAIFAI_REPO ?=
HISTORY_REPO = $(if $(BAIFAI_REPO),$(BAIFAI_REPO),../baifai)
ARCHIVED = 92054d7585a73d4b097bd2fd422bffffcf3c63d6
CURRENT = c3716bd3fb1e9a69dfb2fb1a3dcb9ed0d79c6f92
HISTORY = 2184a5460c33cbfae1d86293f8a9c310427fb6c0
CARGO_FLAGS = --locked --offline
export PYTHONDONTWRITEBYTECODE = 1

.PHONY: build test prove verify replay verify-archives verify-history package reader

build:
	cargo build --release $(CARGO_FLAGS)

test: build
	cargo fmt --check
	cargo clippy $(CARGO_FLAGS) --all-targets -- -D warnings
	cargo test $(CARGO_FLAGS) --release
	python3 tools/run_tests.py "$(BAIFAI_REPO)"

prove: build
	$(P) prove

verify: test prove

replay: build
	python3 -c 'import subprocess, tempfile; t = tempfile.TemporaryDirectory(); subprocess.run(["$(P)", "prove", "--export", t.name + "/proofs.ndjson"], check=True)'

verify-history: build
	$(P) history --verify output/history-latest --revision $(HISTORY)
	$(P) history_paper output/history-latest --check output/paper-history --tip $(HISTORY)

verify-archives: verify-history
	$(P) audit output/pilot
	$(P) audit output/core
	$(P) check_paper output/core output/paper-core --compiler-source fixtures/seed.wire.json
	$(P) check_paper output/pilot output/paper-pilot --compiler-source fixtures/seed.wire.json --history output/history-latest
	$(P) bootstrap --verify --repo "$(HISTORY_REPO)" --revision $(ARCHIVED) --out output/archived
	$(P) bootstrap --verify --repo "$(HISTORY_REPO)" --revision $(CURRENT) --out output/current
	$(P) check_paper output/current/stage2 output/paper-current --compiler-source fixtures/current.bf2.json --history output/history-latest

reader: build
	$(P) explain --book --out output/BAIFAI-Reader.html

package: build
	python3 tools/package.py
