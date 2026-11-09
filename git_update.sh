#!/bin/bash

read -p "Git Message: " input

git add .
git commit -m $input
git push origin main
