#!/usr/bin/env bash
# Namų darbų taškai: kiekvienam ND paleidžia jo testus (ctest -L ndNN) ir
# parašo lentelę, pvz. „ND 1 – Kvitas: 10/10 ✓", „ND 2 – …: 0/10 (dar
# nepadaryta)". ND gauna 10 taškų, kai praeina visi jo testai. Lentelė
# rodoma paleidimo santraukoje (Summary) ir žingsnio „Taškai / Points"
# žurnale. Šis žingsnis niekada neraudonuoja.
#
# Homework points: runs each homework's tests (ctest -L ndNN) and writes a
# table, e.g. "ND 1 – Kvitas: 10/10 ✓", "ND 2 – …: 0/10 (not done yet)".
# A homework gets 10 points when all its tests pass. The table is shown in
# the run's Summary and in the log of the "Taškai / Points" step. This step
# never turns red.
set -u

namu_darbai=(
  "nd01|ND 1 – Kvitas"
  "nd02|ND 2 – Semestro suvestinė"
  "nd03|ND 3 – Egzamino rezultatai"
  "nd04|ND 4 – Stipendija"
  "nd05|ND 5 – Trupmena"
  "nd06|ND 6 – Pažymių knygelė"
  "nd07|ND 7 – Knygelė moduliais"
  "nd08|ND 8 – Spalvos"
  "nd09|ND 9 – Knygelė su vardu"
  "nd10|ND 10 – Knygelė su struktūromis"
  "nd11|ND 11 – Knygelė su failu"
  "nd12|ND 12 – Knygelė dinaminėje atmintyje"
)
uz_nd=10

santrauka="${GITHUB_STEP_SUMMARY:-/dev/null}"
eilutes=""
is_viso=0
daugiausia=0

for nd in "${namu_darbai[@]}"; do
  zyma="${nd%%|*}"
  vardas="${nd#*|}"
  daugiausia=$((daugiausia + uz_nd))

  isvestis="$(timeout 120 ctest --preset ci -L "$zyma" 2>&1)"
  rezultatas="$(grep -oE '[0-9]+ tests failed out of [0-9]+' <<<"$isvestis" | tail -n 1)"

  if [ -z "$rezultatas" ]; then
    taskai=0
    busena="0/$uz_nd (testų nepavyko paleisti / the tests could not run)"
  else
    nepraejo="${rezultatas%% *}"
    is_kiek="${rezultatas##* }"
    praejo=$((is_kiek - nepraejo))
    if [ "$nepraejo" -eq 0 ]; then
      taskai=$uz_nd
      busena="$uz_nd/$uz_nd ✓"
    elif [ "$praejo" -eq 0 ]; then
      taskai=0
      busena="0/$uz_nd (dar nepadaryta / not done yet)"
    else
      taskai=0
      busena="0/$uz_nd (dar nebaigta: praeina $praejo iš $is_kiek testų / not finished: $praejo of $is_kiek tests pass)"
    fi
  fi

  is_viso=$((is_viso + taskai))
  echo "$vardas: $busena"
  eilutes+="| $vardas | $busena |"$'\n'
done

echo
echo "Iš viso / Total: $is_viso/$daugiausia"
echo "0 prie dar nepadaryto namų darbo – normalu. / 0 for homework you haven't done yet is normal."

{
  echo "## Namų darbai / Homework"
  echo
  echo "| Namų darbas / Homework | Taškai / Points |"
  echo "|---|---|"
  printf '%s' "$eilutes"
  echo "| **Iš viso / Total** | **$is_viso/$daugiausia** |"
  echo
  echo "0 prie dar nepadaryto namų darbo – normalu: taškai atsiras, kai praeis visi to namų darbo testai."
  echo "0 for homework you haven't done yet is normal: the points appear once all of its tests pass."
} >>"$santrauka"

# GitHub Classroom taškus skaito iš šių dviejų pranešimų.
# GitHub Classroom reads the points from these two notices.
echo "::notice title=Autograding complete::Points $is_viso/$daugiausia"
echo "::notice title=Autograding report::{\"totalPoints\":$is_viso,\"maxPoints\":$daugiausia}"
exit 0
