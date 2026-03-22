#!/bin/sh 

if [ $# -ne 1 ]; then
	echo "Usage: scripts/bump_version.sh <new version>"
	exit 1
fi 

sed -i README.md -e "s|version [0-9]*\.[0-9]*\.[0-9]*|version $1|"
sed -i templates/index.html -e "s|Версия [0-9]*\.[0-9]*\.[0-9]*|Версия $1|"

