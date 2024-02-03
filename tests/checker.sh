# PARAMS
BIN="./../src/42sh"
REF="bash --posix"
REPORT="report.xml"


if [ ! -f $BIN ]; then
	echo "Binary not found"
	ls ../src
	exit 1
fi

# variables
BOLD="\e[1m"
YELLOW="\033[0;33m"
GREY="\033[38;5;244m"
PURPLE="\033[0;35m"
BLUE="\033[0;36m"
RED="\e[0;31m"
END="\033[0m"

# FUNCTIONS

PRT=$(echo -e "\nexit\n" | $BIN | tail -n 2 | head -n 1 | sed "s/\x1B\[[0-9;]\{1,\}[A-Za-z]//g" | sed 's/exit$//')
REMOVE_COLORS="sed s/\x1B\[[0-9;]\{1,\}[A-Za-z]//g"
REMOVE_EXIT="grep -v exit$"

execute_tests_prompt()
{
	rm -rf outfiles/*
	rm -rf bash_outfiles/*
	BASH_OUTPUT=$(echo -e "$line" | $REF 2>/dev/null)
	BASH_OUTPUTERR=$(echo -e $line | $REF 2>&1 >/dev/null)
	BASH_EXITCODE=$(echo $?)
	BASH_OUTFILES=$(cp outfiles/* bash_outfiles &>/dev/null)

	rm -rf outfiles/*
	rm -rf bin_outfiles/*
	BIN_OUTPUT=$(echo -e "$line" | $BIN 2>/dev/null | $REMOVE_COLORS | grep -vF "$PRT" | $REMOVE_EXIT)
	BIN_OUTPUTERR=$(echo -e $line | $BIN 2>&1 >/dev/null)
	BIN_EXITCODE=$(echo -e "$BIN\n$line\necho \$?\nexit" | bash 2>/dev/null | $REMOVE_COLORS | grep -vF "$PRT" | $REMOVE_EXIT | tail -n 1)
	BIN_OUTFILES=$(cp outfiles/* bin_outfiles &>/dev/null)

	OUTFILES_DIFF=$(diff bash_outfiles bin_outfiles)
}

execute_tests_string()
{
	start=$(date +'%s.%N')

	TIMEOUT_SEC=0.3
	rm -rf outfiles/*
	rm -rf bash_outfiles/*
	BASH_OUTPUT=$($REF -c "$line" 2>/dev/null)
	BASH_OUTPUTERR=$($REF -c "$line" 2>&1 >/dev/null)
	BASH_EXITCODE=$?
	BASH_OUTFILES=$(cp outfiles/* bash_outfiles &>/dev/null)

	rm -rf outfiles/*
	rm -rf bin_outfiles/*
	BIN_OUTPUT=$(timeout $TIMEOUT_SEC $BIN -c "$line" 2>/dev/null)
	BIN_EXITCODE=$?
	if [ $BIN_EXITCODE = 124 ]; then
		BIN_OUTPUTERR="ERROR TIMEOUT"
	else
		BIN_OUTPUTERR=$($BIN -c "$line" 2>&1 >/dev/null)
		$BIN -c "$line" 2>/dev/null >/dev/null
		BIN_EXITCODE=$?
	fi

	end=$(date +'%s.%N')
	BIN_TIME=$(echo "$end - $start" | bc -l | awk '{printf "%.6f", $1}')
	BIN_OUTFILES=$(cp outfiles/* bin_outfiles &>/dev/null)

	OUTFILES_DIFF=$(diff bash_outfiles bin_outfiles)
}

print_test_result()
{
	if [[ "$BIN_OUTPUT" == "$BASH_OUTPUT" && "$BIN_EXITCODE" == "$BASH_EXITCODE" && -z $OUTFILES_DIFF ]]; then
		echo -ne ✅
		echo -e $GREY " $name" $END
		((passed++))
	else
		echo -ne ❌
		echo -e $GREY " $name" $END

		if [ "$BIN_OUTPUT" != "$BASH_OUTPUT" ]; then
			echo -e '  ' $PURPLE bash output: $END
			echo $BASH_OUTPUT
			echo -e '  ' $BLUE '42sh' output: $END
			echo $BIN_OUTPUT
		fi

		if [ "$BIN_EXITCODE" != "$BASH_EXITCODE" ]; then
			echo -e '  ' $PURPLE bash exitcode: '"'$BASH_EXITCODE'"' $END
			echo -e '  ' $BLUE '42sh' exitcode: '"'$BIN_EXITCODE'"' $END
		fi

		if [ "$OUTFILES_DIFF" ]; then
			echo $OUTFILES_DIFF
		fi
		if [ "$BASH_OUTPUTERR" != "$BIN_OUTPUTERR" ]; then
			echo -e '  ' $PURPLE bash outputerr: $BASH_OUTPUTERR $END
			echo -e '  ' $BLUE '42sh' outputerr: $BIN_OUTPUTERR $END
		fi

		echo -e ''
	fi
}

log_test_result()
{
	nline=$(echo $name | sed 's/\&/\&#38;/g' | sed 's/</\&#60;/g' | sed 's/>/\&#62;/g' | sed "s/'/\&#39;/g" | sed 's/\"/\&#34;/g' | sed 's/\\/\&#92;/g')
	if [[ "$BIN_OUTPUT" == "$BASH_OUTPUT" && "$BIN_EXITCODE" == "$BASH_EXITCODE" && -z $OUTFILES_DIFF ]]; then
		echo '<'testcase id\=\"$tests\" classname\=\"$testsuitename\" name\=\"$nline\" time=\"$BIN_TIME\"'/>' >>$REPORT
	else
		echo '<'testcase id\=\"$tests\" classname\=\"$testsuitename\" name\=\"$nline\" time=\"$BIN_TIME\"'>' >>$REPORT
		echo '  ' '<failure message="test failed" type="ERROR">' >>$REPORT
		if [ "$BIN_OUTPUT" != "$BASH_OUTPUT" ]; then
			echo '    ' bash output: >>$REPORT
			echo '    ' $BASH_OUTPUT \  >>$REPORT
			echo '    ' '42sh' output: >>$REPORT
			echo '    ' $BIN_OUTPUT | sed 's/\&/\&#38;/g' | sed 's/</\&#60;/g' | sed 's/>/\&#62;/g' | sed "s/'/\&#39;/g" | sed 's/\"/\&#34;/g' | sed 's/\\/\&#92;/g' >>$REPORT
		fi
		if [ "$BIN_EXITCODE" != "$BASH_EXITCODE" ]; then
			echo '    ' bash exitcode: '"'$BASH_EXITCODE'"'· >>$REPORT
			echo '    ' '42sh' exitcode: '"'$BIN_EXITCODE'"' >>$REPORT
		fi
		if [ "$OUTFILES_DIFF" ]; then
			echo '    ' $OUTFILES_DIFF | sed 's/\&/\&#38;/g' | sed 's/</\&#60;/g' | sed 's/>/\&#62;/g' | sed "s/'/\&#39;/g" | sed 's/\"/\&#34;/g' | sed 's/\\/\&#92;/g' >>$REPORT
		fi
		#echo bash outputerr: $BASH_OUTPUTERR | sed 's/\&/\&#38;/g' | sed 's/</\&#60;/g' | sed 's/>/\&#62;/g' | sed "s/'/\&#39;/g" | sed 's/\"/\&#34;/g' | sed 's/\\/\&#92;/g' >>$REPORT
		#echo outputerr: $BIN_OUTPUTERR | sed 's/\&/\&#38;/g' | sed 's/</\&#60;/g' | sed 's/>/\&#62;/g' | sed "s/'/\&#39;/g" | sed 's/\"/\&#34;/g' | sed 's/\\/\&#92;/g' >>$REPORT
		echo '  </failure>' >>$REPORT
		echo '</testcase>' >>$REPORT
	fi
}

run_tests_string()
{
	for file in $sfiles; do
		if [ -r "tests/$file" ] && [ -s "tests/$file" ]; then
			tests=0
			passed=0
			((file_id++))
			echo \<testsuite id\=\"testsuite$file_id\" name\=\"$file\"\> >>$REPORT
			testsuitename=$file
			echo -e $RED $BOLD " ------------ $file" $END
			while read -r line; do
				((tests++))
				name=$line
				execute_tests_string
				print_test_result
				log_test_result
			done <"tests/$file"
			echo \<\/testsuite\> >>$REPORT
			((total_tests += tests))
			((total_passed += passed))
			((total_time += file_time))
		else
			if [ -r "tests/$file" ]; then
				echo "$file test unkown"
			fi
		fi
	done

}

execute_tests_scripts_stdin()
{
	start=$(date +'%s.%N')

	TIMEOUT_SEC=0.3
	rm -rf outfiles/*
	rm -rf bash_outfiles/*
	BASH_OUTPUT=$(cat $file | $REF 2>/dev/null)
	BASH_OUTPUTERR=$(cat $file | $REF 2>&1 >/dev/null)
	BASH_EXITCODE=$(echo $?)
	BASH_OUTFILES=$(cp outfiles/* bash_outfiles &>/dev/null)

	rm -rf outfiles/*
	rm -rf bin_outfiles/*
	BIN_OUTPUT=$(cat $file | timeout $TIMEOUT_SEC $BIN 2>/dev/null)
	BIN_EXITCODE=$?
	if [ $BIN_EXITCODE = 124 ]; then
		BIN_OUTPUTERR="ERROR TIMEOUT"
	else
		BIN_OUTPUTERR=$(cat $file | $BIN 2>&1 >/dev/null)
		cat $file | timeout $TIMEOUT_SEC $BIN 2>/dev/null >/dev/null
		BIN_EXITCODE=$?
	fi
	end=$(date +'%s.%N')
	BIN_TIME=$(echo "$end - $start" | bc -l | awk '{printf "%.6f", $1}')
	BIN_OUTFILES=$(cp outfiles/* bin_outfiles &>/dev/null)

	OUTFILES_DIFF=$(diff bash_outfiles bin_outfiles)
}

run_scripts_stdin()
{
	for folder in $folders; do
		if [ -d tests/$folder ]; then
			tests=0
			passed=0
			((file_id++))
			echo \<testsuite id\=\"testsuite$file_id\" name\=\"$file\"\> >>$REPORT
			testsuitename=$folder
			echo -e $RED $BOLD " ------------ $folder" $END
			for file in tests/$folder/*; do
				((tests++))
				name=$file
				execute_tests_scripts_stdin
				print_test_result
				log_test_result
			done
			echo \<\/testsuite\> >>$REPORT
			((total_tests += tests))
			((total_passed += passed))
			((total_time += file_time))
		else
			echo "$folder does not exists"
		fi
	done
}

run_tests()
{
	rm -rf outfiles
	rm -rf bash_outfiles
	rm -rf bin_outfiles
	mkdir outfiles
	mkdir bash_outfiles
	mkdir bin_outfiles
	rm -f $REPORT
	total_passed=0
	total_tests=0
	file_id=0

	echo '<?xml version="1.0" encoding="UTF-8"?>' >>$REPORT
	echo '<testsuites>' >>$REPORT

	run_tests_string
	run_scripts_stdin

	echo '</testsuites>' >>$REPORT

	rm -rf outfiles
	rm -rf bash_outfiles
	rm -rf bin_outfiles
}

# PROGRAM

echo -e $GREY; bash --version ; echo -e $END

if [ $# -eq 0 ]; then
	#sfiles="0-syntax 1-simple_command 2-if 3-command_lists 4-single_quotes 5-true_false 6-echo 7-comments 21-redirections 22-pipes 23-negation 24-while_until 25-operators 26-double_quotes 27-var 28-for 30-exit 31-cd 32-export 34-dot 35-unset"
	sfiles="4-single_quotes 26-double_quotes"
	#folders="step1 step2 step3"
elif [ $# -eq 1 ] && [ "$1" == "help" ]; then
	echo "run all tests: ./checker"
	echo "run some particular tests: ./checker [testfile1] [testfile2] ..."
	exit 0
else
	sfiles="$@"
fi

run_tests

if [ $total_tests -eq 0 ]; then
	echo error: no tests done
	exit 1
fi

percentage=$(echo "scale=4; $total_passed / $total_tests * 100" | bc)
formatted_percentage=$(printf "%.2f" $percentage)
echo -e $BOLD "$formatted_percentage% tests passed ($total_passed / $total_tests)." $END
