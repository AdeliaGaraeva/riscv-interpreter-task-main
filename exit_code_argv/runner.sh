#!/bin/bash

[ $# -eq 1 ] || { echo "Error: Exactly 1 argument(interpreter) required" >&2; exit 1; }

INTERPRETER=$1
TEST=test_exit_code_argv

$INTERPRETER ./$TEST 1;  code=$?; echo "Exit code: $code, wait for 1";  [ $code -eq 1 ]  || exit 17
$INTERPRETER ./$TEST 5;  code=$?; echo "Exit code: $code, wait for 5";  [ $code -eq 5 ]  || exit 17
$INTERPRETER ./$TEST 99; code=$?; echo "Exit code: $code, wait for 99"; [ $code -eq 99 ] || exit 17
