Subject: PARTIAL result on Erdős Problem #208 — exact squarefree-gap census to 10^11

Hello,

I am submitting a finite partial result on Erdős Problem #208. The problem
remains open (part (ii) in particular); this is not a solution and no prize
is claimed.

Result: complete census of gaps between consecutive squarefree integers
with right endpoint ≤ 10^11. Q(10^11) = 60,792,710,280; maximum gap 14 at
s = 82,462,576,219 (gap 13 once, at s = 47,255,689,914); full gap
distribution for gaps 1..14; for the normalised ratio
r(s) = gap·log log s / log s, the maximum in range is 1.845901130510 at
s = 221,167,421, exactly 17 gaps exceed π²/6, the last at
s = 82,462,576,219; top-20 ratios and checkpoints at 10^6..10^11 tabulated.
Record gaps are known far beyond this range (OEIS A020753–A020755), so no
record is claimed; the exact distribution/exceedance data are the content.

Repository: https://github.com/davidbp87-droid/erdos-208-squarefree-gap-census-1e11

Method and verification: segmented sieve (periodic pattern for p=2,3,5,7,
marking multiples of p² for p≥11), nice -n 10; independent second
implementation (plain segmented sieve) recounts to 10^10 and matches;
Python verifier recomputes to 10^6, checks witnesses by trial division,
recomputes top ratios in high precision, and rejects three mutated
negative controls; clean-copy run.sh passes.

Caveat on novelty/untouched status: searches on 2026-12-25 found no Erdős
Problem a Day submission, no December-2026 Zenodo/DataCite deposit and no
working report for #208, and the distribution data were not found in OEIS
A005117/A076259/A020753–A020755 (b-files/Links checked). However, part (i)
was claimed in December 2026 by Peilin Liu (depending on an unrefereed abc
manuscript) with a Lean bridge by Andrew V. Sutherland; part (ii) remains
open. So the problem is not untouched in the broader sense.

Result class: PARTIAL (finite census).

Consent to publish: yes.
AI disclosure: produced with Muse Spark 1.3 (Meta) under my direction; I did
not personally check the mathematics. Not peer reviewed.

David Balsa <davidbp87@gmail.com>
