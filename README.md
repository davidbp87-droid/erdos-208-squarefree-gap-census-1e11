# Erdős Problem #208 — exact squarefree-gap census to 10^11 (PARTIAL, finite)

**Status: finite partial result only. Erdős Problem #208 is not solved here;
part (ii) remains open and no prize is claimed (none is listed for #208).**

## Problem

Let $s_1<s_2<\cdots$ be the squarefree integers. (i) Is
$s_{n+1}-s_n\ll_\epsilon s_n^\epsilon$ for every $\epsilon>0$?
(ii) Is $s_{n+1}-s_n\le(1+o(1))\frac{\pi^2}{6}\frac{\log s_n}{\log\log s_n}$?
(erdosproblems.com/208.) Erdős showed the constant $\pi^2/6$ in (ii) would
be best possible. Filaseta–Trifonov proved exponent $1/5+o(1)$; Pandey
improved it to $1/5-c$.

## Result (exact, finite)

Complete census of squarefree gaps with right endpoint $\le10^{11}$
(`census208_1e11.csv`):

- squarefree count $Q(10^{11}) = 60{,}792{,}710{,}280$
- maximum gap: **14**, first (and only, in range) at
  $s=82{,}462{,}576{,}219$; gap 13 occurs once, at $s=47{,}255{,}689{,}914$
  (both agree with the record lower ends in OEIS A020754)
- full gap distribution, gaps 1..14:
  32263409594, 19714712360, 7166013722, 1497881720, 93853144, 50066803,
  6279101, 474464, 12515, 6444, 342, 68, 1, 1
- normalised ratio $r(s)=(s_{n+1}-s_n)\log\log s_n/\log s_n$ (the quantity
  part (ii) bounds by $\pi^2/6\approx1.644934$ in the limsup): maximum over
  the range is **1.845901130510** at $s=221{,}167{,}421$ (gap 12); exactly
  **17** gaps in range have $r(s)>\pi^2/6$, the last at
  $s=82{,}462{,}576{,}219$; the top-20 ratios are tabulated in the CSV
- checkpoints at $10^6,\dots,10^{11}$ in the CSV

Record gaps are already known far beyond this range (OEIS A020753–A020755
reach gap 19 near $1.26\times10^{17}$; Mossinghoff–Oliveira e Silva–Trudgian
searched to $10^{18}$), so **no record is claimed**. The data offered are the
exact distribution, first occurrences, exceedance count/list for the
$\pi^2/6$ normalisation, and checkpoints to $10^{11}$, which were not found
in OEIS A005117/A076259/A020753–A020755 (pages, b-files and Links checked
2026-12-25; dated-search caveat).

## Honest scope / "untouched" caveat

Chosen from #200–500 excluding problems already in our `publish-*` set.
Searches on 2026-12-25 found **no Erdős Problem a Day submission (its page
for #208 states nobody has sent an attempt), no December-2026 Zenodo/DataCite
deposit, and no working report for #208**. It is **not** untouched in a
broader sense: in December 2026 Peilin Liu claimed part (i) (depending on an
unrefereed OpenAI abc manuscript; read without independent verification of
the argument or its input) and a Lean bridge by Andrew V. Sutherland
(16 Dec 2026) derives (i) from a short-interval input. Part (ii), the
logarithmic bound this census measures, remains open in those sources.
This package meets the literal criteria only, and says so.

## Method

`census208.c`: segmented sieve; periodic pattern of period
$44100=2^2\cdot3^2\cdot5^2\cdot7^2$ for $p=2,3,5,7$, then mark multiples of
$p^2$ for primes $p\ge11$. Run with `nice -n 10` (user time 6m18s under
heavy machine contention).

## Verification (adversarial)

- `verify208b.c` — independent second implementation (plain segmented
  sieve, no periodic pattern) recounts to $10^{10}$; see
  `verify208b_1e10.log` (checkpoint row must match the CSV).
- `verify208.py` — independent Python recomputation to $10^6$; internal
  consistency (gap counts sum to count$-1$, weighted sum, checkpoints);
  first-occurrence and top-ratio witnesses checked by trial division;
  top ratios recomputed in high precision; three negative controls
  (mutated count/gap-count/first-occurrence must be rejected).
- Clean-copy test: `run.sh` rebuilds from source in a fresh directory,
  reruns $10^9$, and checks the checkpoint row against the shipped CSV.

## Reproduce

```sh
gcc -O3 -march=native -o census208 census208.c -lm
nice -n 10 ./census208 100000000000 > census208_1e11.csv
gcc -O3 -march=native -o verify208b verify208b.c -lm
nice -n 10 ./verify208b 10000000000
python3 verify208.py census208_1e11.csv
```

## Disclosure

Produced with AI assistance (Muse Spark 1.3, Meta) under the direction of
David Balsa, who did not personally check the mathematics. Not peer
reviewed. Consent to publish: yes.
