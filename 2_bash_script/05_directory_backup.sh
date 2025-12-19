#!/bin/bash
src="/home/hardik/OS"
dest="/home/hardik/backup"

mkdir -p "$dest"
cp -r "$src" "$dest"

echo "Backup completed."
