#!/bin/bash
file=$1

cat $1 | sort -n | uniq -c | sort -n | head -n 3
