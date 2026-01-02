#!/bin/bash
<<Documentation
name: Nishad S. Taksande
Date: 7-Dec-21
Assignment Title:15_rename_cur_dir.sh
Description:
 Pass new name through command-line.
• After executing this script your current directory will be renamed to given
name

Sample I/p : ./15_rename_cur_dir.sh copper7
Sample O/p : current directory name copper7
Error : Current directory name and copper7 both are same, Please pass new name

Documentation

echo "current directory name $(basename $PWD)"
old_name=$(basename $PWD)
cd ..							#going back to a previous directory in heirarchy to change the current directory name
if [ $# -eq 1 ]					#again this is risky because the current script file might be unrecognisable due to name change
then
	if [ "$1" != "$old_name" ]
	then
		mv "$old_name" "$1"		#rename operation
	else
		echo "Error : Current directory name and $1 both are same, Please pass new name"
	fi
else
	echo "Error : Please pass the new directory name"
fi

