#!/bin/bash

read  -p "Enter the string: " input

cleaned=$(echo "$input" | tr -d '[:space:]' | tr '[:upper:]' ':lower:')

reversed=$(echo "$cleaned" | rev)

if [[ "$cleaned" == "$reversed" ]]; then
	echo "Palindrome"
else
	echo "Not a palindrome"
fi
