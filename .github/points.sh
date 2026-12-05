#!/usr/bin/env bash
# Homework points: runs each homework's tests (ctest -L hwNN) and writes a
# table, e.g. "HW 1 (Receipt): 10/10 ✓", "HW 2 (Semester summary): 0/10
# (not done yet)". A homework gets 10 points when all its tests pass. The
# table is shown in the run's Summary and in the log of the "Points" step.
# This step never turns red.
set -u

homework=(
  "hw01|HW 1 (Receipt)"
  "hw02|HW 2 (Semester summary)"
  "hw03|HW 3 (Exam results)"
  "hw04|HW 4 (Scholarship)"
  "hw05|HW 5 (Fraction)"
  "hw06|HW 6 (Gradebook)"
  "hw07|HW 7 (Gradebook in modules)"
  "hw08|HW 8 (Colors)"
  "hw09|HW 9 (Gradebook with names)"
  "hw10|HW 10 (Gradebook with structs)"
  "hw11|HW 11 (Gradebook with a file)"
  "hw12|HW 12 (Gradebook in dynamic memory)"
)
per_hw=10

summary="${GITHUB_STEP_SUMMARY:-/dev/null}"
rows=""
total=0
max=0

for hw in "${homework[@]}"; do
  label="${hw%%|*}"
  name="${hw#*|}"
  max=$((max + per_hw))

  output="$(timeout 120 ctest --preset ci -L "$label" 2>&1)"
  result="$(grep -oE '[0-9]+ tests failed out of [0-9]+' <<<"$output" | tail -n 1)"

  if [ -z "$result" ]; then
    points=0
    status="0/$per_hw (the tests could not run)"
  else
    failed="${result%% *}"
    of="${result##* }"
    passed=$((of - failed))
    if [ "$failed" -eq 0 ]; then
      points=$per_hw
      status="$per_hw/$per_hw ✓"
    elif [ "$passed" -eq 0 ]; then
      points=0
      status="0/$per_hw (not done yet)"
    else
      points=0
      status="0/$per_hw (not finished: $passed of $of tests pass)"
    fi
  fi

  total=$((total + points))
  echo "$name: $status"
  rows+="| $name | $status |"$'\n'
done

echo
echo "Total: $total/$max"
echo "0 for homework you haven't done yet is normal."

{
  echo "## Homework"
  echo
  echo "| Homework | Points |"
  echo "|---|---|"
  printf '%s' "$rows"
  echo "| **Total** | **$total/$max** |"
  echo
  echo "0 for homework you haven't done yet is normal: the points appear once all of its tests pass."
} >>"$summary"

# GitHub Classroom reads the points from these two notices.
echo "::notice title=Autograding complete::Points $total/$max"
echo "::notice title=Autograding report::{\"totalPoints\":$total,\"maxPoints\":$max}"
exit 0
