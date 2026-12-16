CXX ?= g++
CXXFLAGS ?= -std=c++17 -O3 -pthread -UNDEBUG -Wall -Wextra
SANFLAGS ?= -std=c++17 -O2 -pthread -fsanitize=address,undefined -fno-sanitize-recover=all -UNDEBUG -Wall -Wextra

HO_A0_VALLEY ?= 0.00100
HO_REM_VALLEY ?= 0.00150
HO_A0_R1 ?= -0.00500
HO_REM_R1 ?= 0.00020

BIN_MAIN := build/seal_02400_exact
BIN_FUZZ := build/verify_primitives_fuzz
BIN_EMIT := build/emit_cert
BIN_VCERT := build/verify_cert

.PHONY: all build build-cert verify-fuzz verify-m verify-cert-m verify-smoke verify-all verify-all-logged sha256 pdf clean

all: sha256 build build-cert verify-fuzz verify-m verify-cert-m

build:
	@mkdir -p build
	$(CXX) $(CXXFLAGS) code/seal_02400_exact.cpp -o $(BIN_MAIN)

# Build the two-layer prover (emit_cert) and zero-float standalone verifier (verify_cert)
build-cert:
	@mkdir -p build
	@if grep -nE '(\bdouble\b|\bfloat\b|<cmath>|math\.h)' code/verify_cert.cpp | grep -vE '^[0-9]+:[[:space:]]*//' | grep -v 'zero-float'; then \
		echo "ERROR: Floating-point token detected in code/verify_cert.cpp!" >&2; exit 1; \
	fi
	$(CXX) $(CXXFLAGS) -Werror code/verify_cert.cpp -o $(BIN_VCERT)
	$(CXX) $(CXXFLAGS) -Werror code/emit_cert.cpp -o $(BIN_EMIT)

# Independent zero-float verification of W_cal24 + M1 (9 slabs) + static M0 certificate (+ tamper rejection check)
verify-cert-m: build-cert
	./$(BIN_VCERT) M1
	gzip -dc certs/cert_M0.bin.gz | ./$(BIN_VCERT) M0 -
	@python3 -c 'import gzip, subprocess, tempfile, os; d = bytearray(gzip.open("certs/cert_M0.bin.gz","rb").read()); d[len(d)//2] ^= 1; f = tempfile.NamedTemporaryFile(delete=False); f.write(d); f.close(); r = subprocess.run(["./$(BIN_VCERT)", "M0", f.name], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL); os.unlink(f.name); assert r.returncode != 0, "Tampered cert was not rejected!"; print("[PASS] Tampered M0 certificate correctly rejected (exit", r.returncode, ")")'

# ASan/UBSan test harness for primitives & Lemma A (~5 s)
verify-fuzz:
	@mkdir -p build
	$(CXX) $(SANFLAGS) code/verify_primitives_fuzz.cpp -o $(BIN_FUZZ)
	./$(BIN_FUZZ)

# Certify W_cal24 + Region M1 (9 slabs) + Region M0 (3D octree, 48,499 leaves) (~20 s on 10 cores)
verify-m: build
	./$(BIN_MAIN) M

# Fast subtree smoke tests across Regions L, R1, R2A, R2B (<5 s)
verify-smoke: build
	./$(BIN_MAIN) L 0 16
	./$(BIN_MAIN) R1 0 16
	./$(BIN_MAIN) R2A 0 16
	./$(BIN_MAIN) R2B 0 16

# Full exhaustive proof across M + L + R1 + R2A + R2B (~7 min total on 122-core server)
verify-all: build
	./$(BIN_MAIN) M
	HO_A0=$(HO_A0_VALLEY) HO_REM=$(HO_REM_VALLEY) ./$(BIN_MAIN) L
	HO_A0=$(HO_A0_R1) HO_REM=$(HO_REM_R1) ./$(BIN_MAIN) R1
	HO_A0=$(HO_A0_VALLEY) HO_REM=$(HO_REM_VALLEY) ./$(BIN_MAIN) R2A
	HO_A0=$(HO_A0_VALLEY) HO_REM=$(HO_REM_VALLEY) ./$(BIN_MAIN) R2B

# Re-run with full UTC/host/compiler/SHA-256 provenance headers into logs_repro/
verify-all-logged: build
	@set -e; \
	mkdir -p logs_repro; \
	for mode in M L R1 R2A R2B; do \
		out="logs_repro/seal_02400_$${mode}.log"; \
		if [ "$$mode" = "R1" ]; then \
			a0="$(HO_A0_R1)"; rm="$(HO_REM_R1)"; \
		else \
			a0="$(HO_A0_VALLEY)"; rm="$(HO_REM_VALLEY)"; \
		fi; \
		echo "Running HO_A0=$$a0 HO_REM=$$rm ./$(BIN_MAIN) $$mode -> $$out"; \
		{ \
			echo "=== REPRODUCIBILITY PROVENANCE ==="; \
			date -u +"UTC timestamp : %Y-%m-%dT%H:%M:%SZ"; \
			echo "Host / Kernel : $$(uname -a)"; \
			echo "Compiler      : $$($(CXX) --version | head -n 1)"; \
			echo "Source SHA256 :"; \
			(command -v sha256sum >/dev/null 2>&1 && sha256sum code/seal_02400_exact.cpp || shasum -a 256 code/seal_02400_exact.cpp); \
			echo "Flags         : $(CXXFLAGS)"; \
			echo "Env / Tuning  : HO_A0=$$a0 HO_REM=$$rm"; \
			echo "Command       : HO_A0=$$a0 HO_REM=$$rm ./$(BIN_MAIN) $$mode"; \
			echo "======================================================================"; \
		} > "$$out"; \
		HO_A0=$$a0 HO_REM=$$rm ./$(BIN_MAIN) $$mode >> "$$out" 2>&1 || { echo "FAILED: $$mode (see $$out)" >&2; exit 1; }; \
	done

# Verify SHA-256 checksums against SHA256SUMS
sha256:
	@(command -v sha256sum >/dev/null 2>&1 && sha256sum -c SHA256SUMS || shasum -a 256 -c SHA256SUMS)

# Compile paper/main.pdf from source (3 passes)
pdf:
	cd paper && pdflatex -interaction=nonstopmode main.tex && pdflatex -interaction=nonstopmode main.tex && pdflatex -interaction=nonstopmode main.tex

clean:
	rm -rf build logs_repro paper/*.aux paper/*.log paper/*.out paper/*.toc paper/*.fls paper/*.fdb_latexmk paper/*.synctex.gz
