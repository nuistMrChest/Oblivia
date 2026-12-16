#!/bin/sh
# Copyright (c) 2026 MrChest
# Licensed under the MIT License
set -eu
export LC_ALL=C
case $1 in
    /*) interpreter=$1 ;;
    *) interpreter=$PWD/$1 ;;
esac
work=${TMPDIR:-/tmp}/oblivia-test-$$
case $work in
    /*) ;;
    *) work=$PWD/$work ;;
esac
mkdir -m 700 "$work"
trap 'rm -rf "$work"' EXIT
cp -R "$(dirname "$0")/data" "$(dirname "$0")/helper.sh" "$work/"
cd "$work"

: >errors
check() {
    printf '%s' "$1" >expected
    : >errors
    { echo '{'; cat; echo '}'; } >test.obl
    run_script
}

run_script() {
    "$interpreter" test.obl >actual 2>stderr
    cmp expected actual
    cmp errors stderr
}

for name in recursion order references; do
    cp "data/$name.out" expected
    cp "data/$name.obl" test.obl
    run_script
done

check '1abc01{ }{  }a1b1diagnostic142' <<'OBL'
ofn echo "sh" "helper.sh" "echo";ofn other "sh" "helper.sh" "echo";
print echo==other;borrow echo,r;borrow r,rr;let g=echo;
print rr(12,"abc")[1];print g("null")[0]==null;print g("0")[0]=="0";
print echo();print echo("");
ofn lines "sh" "helper.sh" "lines";let a=lines();print a[0];print a[1]=="";print a[2];
ofn fail "sh" "helper.sh" "fail";let e=fail();print e[0]==null;print e[1];
ofn missing "oblivia-no-such-program";print missing()[0]==null;
ifn first(arr){return arr[0];}ifn scalar(){return 42;}
print first(echo(scalar()));
OBL

check '|a b|[]|a"b|end\|a\"b' <<'OBL'
ofn args "sh" "helper.sh" "args" "" "a b" "[]" "a\"b" "end\\" "a\\\"b";
print args()[0];
OBL

# Fill both output pipes before the child reads its input.
awk 'BEGIN {for (i=0; i<200000; i++) printf "x"}' >payload
tr x o <payload >expected
printf 200001 >>expected
tr x e <payload >errors
{
    printf '{ofn run "sh" "helper.sh" "large";let a=run("'
    cat payload
    echo '");print a[0];print a[1];}'
} >test.obl
run_script

{
    printf '{ofn close "sh" "helper.sh" "close";print close("'
    cat payload
    echo '")[0]==null;print 7;}'
} >test.obl
printf 17 >expected
: >errors
run_script

# Keep all commands in one session to check recovery after errors.
while IFS='|' read -r command result; do
    printf '%s\n' "$command" >>commands
    printf '>>%s\n' "$result" >>responses
done <<'CASES'
ifn good(x){return x+1;}|Success
ifn bad(){let x=1;borrow x,r;return r;}|Success
bad();|BadArgument
ifn nested(){let a # 1;let x;borrow x,r;a[0]=r;return a;}|Success
nested();|BadArgument
let arr # 1;|Success
print arr[0]+(arr=3);|NotValue
ifn fail(){let x;return unknown;}|Success
fail();|VariableNotFound
fail();|VariableNotFound
print good(3);|4Success
return;|BadStatement
ifn jump(){break;}|Success
jump();|BadStatement
ifn duplicate(x,x){}|Ilegal Statement
good(1,);|BadArgument
good(;|UnpairedParen
good();|BadArgument
print missing==null;|VariableNotFound
let x=null;|Success
x();|BadFunctionCall
x=good;|NotAssigner
print null<1;|NotCalcutalable
x+=1;|NotCalcutalable
print x;|nullSuccess
print !null;|NotCalcutalable
print null+1;|NotCalcutalable
if null:print 1;|NotBoolean
borrow x,r;|Success
x=r;|Success
r();|BadFunctionCall
ofn echo "sh" "helper.sh" "echo";|Success
echo("a\nb");|BadArgument
echo(null);|BadArgument
print echo("ok")[0];|okSuccess
CASES
echo /exit >>commands
"$interpreter" <commands >session 2>stderr
test ! -s stderr
# Terminate the final REPL prompt before passing the session to sed.
printf "\n" >>session
sed -n '/^>>/,$p' session >actual
echo '>>' >>responses
diff responses actual
