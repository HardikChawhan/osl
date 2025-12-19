#!/bin/bash

dir="/home/hardik/OS"

echo "The largest file in $dir is:"
find "$dir" -type f -exec du -h {} + | sort -rh | head -n 1
