awk '
BEGIN {
	FS=" "; OFS="\t"
	print "Name", "Maths", "Physics", "Chem", "Total", "Average", "Result", "Grade"
	print "----------------------------------------------------------------------------"

}
NR > 1 {
	total = $2 + $3 + $4
	avg = total / 3


	result = (avg >= 40) ? "Pass" : "Fail"


	if (avg >= 90 ) grade = "A+"
	else if (avg >= 80) grade = "A"
	else if (avg >= 70) grade = "B"
    	else if (avg >= 60) grade = "C"
    	else if (avg >= 40) grade = "D"
    	else grade = "F"

	print $1, $2, $3, $4, total, avg, result, grade

	class_total += avg
	student_count++
}
END {
	print "----------------------------------------------------------------------------"
	print "class average: ", class_total / student_count
}' student_data.txt
