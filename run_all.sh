#!/bin/bash

targets=(
  ackeermann
  add
  div
  dummy
  if-else
  load-store
  matrix-mul
  quicksort
  shift
  unalign
)

for t in "${targets[@]}"; do
  echo "target: $t..."
  make T="$t"
done