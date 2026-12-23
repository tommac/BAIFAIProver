TARGET_DIR ?= target
P = $(TARGET_DIR)/release/baifaiprover
BAIFAI_REPO ?=
DEFAULT_REPO = $(if $(wildcard ../baifai/target/baifai/rebuilt.bf),../baifai,../../..)
HISTORY_REPO = $(if $(BAIFAI_REPO),$(BAIFAI_REPO),$(DEFAULT_REPO))
BAIFAI_BIN = $(HISTORY_REPO)/target/release/baifai
BAIFAI_GUEST = $(HISTORY_REPO)/target/baifai/rebuilt.bf
ARCHIVED = 92054d7585a73d4b097bd2fd422bffffcf3c63d6
CURRENT = c3716bd3fb1e9a69dfb2fb1a3dcb9ed0d79c6f92
HISTORY = 2184a5460c33cbfae1d86293f8a9c310427fb6c0
CC ?= clang
CFLAGS = -std=c11 -O3 -Wall -Wextra -Werror -DKTR_ARENA_BYTES=268435456u -DBAIFAIPROVER_ROOT="\"$(CURDIR)\""
export PYTHONDONTWRITEBYTECODE = 1

.PHONY: build regen test prove verify replay verify-archives verify-history package reader

build: $(P)

regen:
	BAIFAI_COMPILER="$(BAIFAI_GUEST)" "$(BAIFAI_BIN)" assemble prover/prover.bfc prover/prover.bf --no-cache --json >/dev/null
	"$(BAIFAI_BIN)" run prover/prover.bf --no-cache --json >/dev/null
	"$(BAIFAI_BIN)" bindgen prover/prover.bf --targets c11 --out prover/c11 --no-cache --json >/dev/null
	rm -f prover/c11/ktr_ps5_pal.h

$(P): prover/shim.c prover/c11/ktr_guest.c prover/c11/ktr_abi.h
	@test -z "$$(find . -not -path './target*' -not -path './output*' -not -path './tmp*' -not -path './.git*' \( -name '*.rs' -o -name 'Cargo.toml' -o -name 'Cargo.lock' \))" || (echo "E_ZERO_RUST: Rust/Cargo files forbidden in BAIFAIProver" >&2; exit 1)
	@mkdir -p $(dir $(P))
	$(CC) $(CFLAGS) -I prover/c11 prover/shim.c prover/c11/ktr_guest.c -lpthread -o $(P)

test: build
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
