# qforge-lab-nonabelian-frobenius-bb-w7

Non-abelian Frobenius / bivariate bicycle (w=7) finite lab results for qforge-lab.

## Guardrails

- `QPU = false`
- `clay_proof = 0`
- No RSA/AES compromise claims
- Distance labels: **EXACT** lower bounds vs ISD **upper** bounds are written separately

## This fast-forward (Campaign 34 closure)

1. `exact/exact_bb_distances_settled.json` (sha256 `5509ec40…`) — six exact zero-DRAT codes including `Z7sq` `[[294,18,20]]`.
2. `wave16/wave16_z73_exhaustive.json` (sha256 `a0a72ceb…`) — exhaustive 85/85 orbit sweep + `k=18` ceiling on `Z_73 ⋊_8 Z_3`.
3. `prover/c35_z73_438_exact_d20.cpp` (sha256 `20c266f8…`) — exact zero-DRAT prover for champion `#1` `[[438,18]]`.
   - **EXACT:** `d_Z >= 20` and `d_X >= 20` (independent E-core replay).
   - **Interval framing:** `d ∈ [20, 28]` where the lower end is EXACT and the upper end is only an ISD / construction upper bound written as `<=` (not exact).
   - Therefore: `kd_data^2/n >= 16.4384` EXACT; any `kd_circ^2/n` figure that uses the ISD side must stay labeled `<=`.
4. `stim/` — AJ1.1 Part C 50k Stim summary (`F8-196-12-w7` BP+OSD4: `0/50k` Z, `1/50k` X).
5. `wave17/wave17_jordan_lifts.json` (sha256 `74db93b0…`) — Even-Sheet `Z_2`-lift ceiling negative result (`[[588,30]] <= 24`, `[[876,36]] <= 28`).

## HOLD (not in this repo)

Campaign 35 `N_min(11)` materials (`c35_fon11_prefix_gen.cpp`, fon11 kernels) remain HOLD.

Aliases: `node-a` / `node-b` / `qforge-lab`.
