# qforge-lab-nonabelian-frobenius-bb-w7

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Exact zero-DRAT distance settlements and supporting audits for weight-7 non-abelian Frobenius / bivariate-bicycle style codes, including the Symons-192 re-certification and the first settled `[[294,18]]` non-abelian Frobenius example at exact `d=20`.

Classical algebraic MITM / zero-DRAT proving only; no quantum hardware used.

## Key results

| Code / item | Value | Framing | Source |
|---|---|---|---|
| IBM-Gross [[144,12,12]] | EXACT d_Z=12, d_X=12 | **EXACT** | `exact/exact_bb_distances_settled.json` |
| F16-180-16 | EXACT d_Z=12, d_X=12 | **EXACT** | `exact/exact_bb_distances_settled.json` |
| Champion #2 | EXACT d_Z=13, d_X=13 | **EXACT** | `exact/exact_bb_distances_settled.json` |
| Champion #1 F8-196 | EXACT d_Z=17, d_X=17 | **EXACT** | `exact/exact_bb_distances_settled.json` |
| Symons-192-20-w8 [[192,20,16]] | EXACT d_Z=16, d_X=16 | **EXACT** | `exact/exact_bb_distances_settled.json` |
| Z7sq_k18_antiAlign_#1 [[294,18,20]] | EXACT d_Z=20, d_X=20 | **EXACT** | `exact/exact_bb_distances_settled.json` |
| `Z_73 ⋊_8 Z_3` `[[438,18]]` | EXACT `d_Z≥20`, `d_X≥20` (prover + JSON) | **EXACT** lower bound; ISD/construction upper bounds stay `≤` | `prover/c35_z73_438_exact_d20.cpp`, `wave16/` |
| Even-sheet Jordan lifts | `[[588,30]] ≤ 24`, `[[876,36]] ≤ 28` | **upper bound only** (negative ceiling result) | `wave17/wave17_jordan_lifts.json` |

## How to verify

```bash
python3 -c "import json; print([(c['label'], c['exact_d_Z'], c['exact_d_X']) for c in json.load(open('exact/exact_bb_distances_settled.json'))['settled_codes']])"
# compile+run exact d20 prover if you have a C++17 toolchain (minutes on a few E-cores):
# c++ -O3 -std=c++17 prover/c35_z73_438_exact_d20.cpp -o /tmp/d20 && /tmp/d20 19
```

## Layout

- `exact/` — settled exact-distance JSON
- `prover/` — C++ exact d≥20 prover
- `wave16/` / `wave17/` — exhaustive / negative-lift audits
- `stim/` — AJ1.1 Part C Stim summary JSON
- `codes/` — code parameter tables (if present)

## Scope and limits

- Label every ISD / heuristic figure as `≤`. Only zero-DRAT / algebraic certificates earn `EXACT`.
- No RSA/AES claims.

## Related repos

Other public `qforge-lab-*` packages in this org:

- [qforge-lab-ai22-lean-affine-fonollosa](https://github.com/cloudseedingtechnologies-ux/qforge-lab-ai22-lean-affine-fonollosa) — Lean formalizations of an affine short discrete-log collision lemma and a Fonollosa upper-bound statement
- [qforge-lab-bb-circuits](https://github.com/cloudseedingtechnologies-ux/qforge-lab-bb-circuits) — Circuit-level checks for bivariate-bicycle qLDPC codes (schedules, Stim, DRAT)
- [qforge-lab-bb-codes](https://github.com/cloudseedingtechnologies-ux/qforge-lab-bb-codes) — Independent distance lower/upper checks for BB-144 and BB-192
- [qforge-lab-bb-w7-asymmetric-c34prep](https://github.com/cloudseedingtechnologies-ux/qforge-lab-bb-w7-asymmetric-c34prep) — Asymmetric weight-7 bivariate-bicycle constructions and prep artifacts
- [qforge-lab-bh4-catalog](https://github.com/cloudseedingtechnologies-ux/qforge-lab-bh4-catalog) — Catalog of BH4-related finite constructions and checkers
- [qforge-lab-c36-z127-exact-d16-and-peel-gate](https://github.com/cloudseedingtechnologies-ux/qforge-lab-c36-z127-exact-d16-and-peel-gate) — CPU-verified EXACT d ≥ 16 for two [[1778,56,≤64]] Z127 2BGA codes, plus a pre-silicon sm_86 peel-kernel gate
- [qforge-lab-carbon-lean-c34prep](https://github.com/cloudseedingtechnologies-ux/qforge-lab-carbon-lean-c34prep) — Carbon/Cobalt Lean 4.36 dual-kernel proof suite (#1–#50)
- [qforge-lab-fonollosa-n10-641-755](https://github.com/cloudseedingtechnologies-ux/qforge-lab-fonollosa-n10-641-755) — Fonollosa N_min(10) band receipts for moduli 641–755
- [qforge-lab-fonollosa-n10-closure-1016](https://github.com/cloudseedingtechnologies-ux/qforge-lab-fonollosa-n10-closure-1016) — Conditional exact settlement N_min(10)=1016 with 569–1015 chain
- [qforge-lab-fonollosa-n11-analytic-1028](https://github.com/cloudseedingtechnologies-ux/qforge-lab-fonollosa-n11-analytic-1028) — Lean N_min(11) ≥ 1028 analytic kill and mod-8 cap c_8 ≤ 4
- [qforge-lab-fonollosa-n11-analytic-1038-lean50](https://github.com/cloudseedingtechnologies-ux/qforge-lab-fonollosa-n11-analytic-1038-lean50) — Lean proofs #44–#50: machine-checked N_min(11) ≥ 1038 (50/50 dual-kernel vault)
- [qforge-lab-j1j2-singlet-triplet-crossing-brackets](https://github.com/cloudseedingtechnologies-ux/qforge-lab-j1j2-singlet-triplet-crossing-brackets) — Certified singlet-triplet crossing brackets for the J1-J2 Heisenberg ring, N = 16–34
- [qforge-lab-lean-fonollosa-bb](https://github.com/cloudseedingtechnologies-ux/qforge-lab-lean-fonollosa-bb) — Lean + ledger tooling around Fonollosa / BB finite results
- [qforge-lab-lean-qpe](https://github.com/cloudseedingtechnologies-ux/qforge-lab-lean-qpe) — Lean formalizations of QPE coset law and Shor end-to-end lemmas
- [qforge-lab-nonabelian-2bga-w8-sl2f8-z127](https://github.com/cloudseedingtechnologies-ux/qforge-lab-nonabelian-2bga-w8-sl2f8-z127) — Non-abelian 2BGA / SL(2,F8) distance frontier (exact and upper bounds)
- [qforge-lab-shor-credit-study](https://github.com/cloudseedingtechnologies-ux/qforge-lab-shor-credit-study) — Finite classical Shor post-processing credit study with null baselines
- [qforge-lab-starlight-30q-frobenius-v164](https://github.com/cloudseedingtechnologies-ux/qforge-lab-starlight-30q-frobenius-v164) — ≤30-qubit classical Frobenius statevector kernels + V164 exact-integer LLL
- [qforge-lab-starlight-lightning](https://github.com/cloudseedingtechnologies-ux/qforge-lab-starlight-lightning) — Starlight/Lightning quantum-language and simulation stack artifacts
- [qforge-lab-starlight-v165-long-register](https://github.com/cloudseedingtechnologies-ux/qforge-lab-starlight-v165-long-register) — V164 two-shot decoder with a longer phase register (2000 seeded trials, bound comparison)
- [qforge-lab-symons192-exact-d16-closure](https://github.com/cloudseedingtechnologies-ux/qforge-lab-symons192-exact-d16-closure) — EXACT distance d=16 closure for Symons-192 [[192,20]]
- [qforge-lab-symons192-w15-cover-c33](https://github.com/cloudseedingtechnologies-ux/qforge-lab-symons192-w15-cover-c33) — DRAT-certified d≥15 cover ledger for Symons-192 (pre-exact-d16)
- [qforge-lab-zerospill-sm86-gpu-engines](https://github.com/cloudseedingtechnologies-ux/qforge-lab-zerospill-sm86-gpu-engines) — Zero-spill sm_86 GPU engines: live Fonollosa beachhead + pre-silicon stacks

## License

MIT — see [`LICENSE`](LICENSE).
