# Copyright (c) 2026 MrChest
# Licensed under the MIT License
"""Run the same function regressions against a local or cross-platform build."""

import os
from pathlib import Path
import subprocess
import sys
import tempfile


def child(mode):
    if mode == "echo":
        sys.stdout.buffer.write(sys.stdin.buffer.read())
    elif mode == "args":
        print("|".join(sys.argv[3:]))
    elif mode == "fail":
        print("discard")
        sys.stderr.write("diagnostic")
        sys.exit(5)
    elif mode == "lines":
        sys.stdout.buffer.write(b"a\r\n\r\nb")
    elif mode == "large":
        sys.stdout.buffer.write(b"o" * 200000 + b"\n")
        sys.stderr.buffer.write(b"e" * 200000)
        print(len(sys.stdin.buffer.read()))
    elif mode == "close":
        os.close(0)


if sys.argv[1] == "--child":
    child(sys.argv[2])
    sys.exit(0)


def literal(text):
    return '"' + str(text).replace("\\", "\\\\").replace('"', '\\"') + '"'


def invoke(args, data=""):
    return subprocess.run(
        [sys.argv[1], *args], input=data, capture_output=True, encoding="utf-8",
        check=True, timeout=20,
    )


def script(code, expected, stderr=""):
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "test.obl"
        path.write_text("{\n" + code + "\n}", encoding="utf-8")
        result = invoke([path])
        if result.stdout != expected or result.stderr != stderr:
            raise AssertionError((code[:300], result.stdout[:300], result.stderr[:300]))


script("""
ifn add(a,b){return a+b;}
ifn mul(a,b){return a*b;}
print 1+add(2,mul(3,4))*5;
ifn fact(n){if n<=1:return 1;return n*fact(n-1);}
let n=5;print fact(n);print n;
ifn apply(f,x){return f(x);}
let g=fact;borrow g,r;borrow r,rr;print apply(rr,3);print (g)(3);
ifn read(){return n;}
ifn shadow(n){return read();}
print shadow(9);
ifn early(){while 1:{if 1:{let tmp=7;return tmp;}}}
ifn empty(){} ifn zero(){return;}
print early();print empty();print zero();
""", "711205669700")

script("""
let x=0;
ifn step(){x+=1;return x;}
step();print x+step();while step()<5:{}print x;
ifn a(){return step()+1;}ifn b(y){return step()+1;}
print a==b;print x;
ifn c(){return a(1);}ifn d(){return a(2);}print c!=d;
ifn f(x){return 7;}print f(f=0);
""", "451517")

script("""
let x=null;let y=x;print y;print null==x;print null!=0;print null=="null";
let a # 2;let obj @;obj+=key;
borrow x,r;borrow r,rr;
{let tmp=5;borrow tmp,t;r=t;a[0]=t;obj->key=t;a[1]=t;a[1]=42;}
print r;print rr;print a[0];print obj->key;print a[1];
r=3;print rr;
ifn identity(v){return v;}let q=identity(rr);r=4;print q;
""", "null110nullnullnullnull4234")

runner = " ".join(map(literal, [sys.executable, Path(__file__).resolve(), "--child"]))
script(f"""
ofn echo {runner} "echo";ofn other {runner} "echo";
print echo==other;borrow echo,r;borrow r,rr;let g=echo;
print rr(12,"abc")[1];print g("null")[0]==null;print g("0")[0]=="0";
print echo();print echo("");
ofn lines {runner} "lines";let a=lines();print a[0];print a[1]=="";print a[2];
ofn fail {runner} "fail";let e=fail();print e[0]==null;print e[1];
ofn missing "oblivia-no-such-program";print missing()[0]==null;
ifn first(arr){{return arr[0];}}ifn scalar(){{return 42;}}
print first(echo(scalar()));
""", "1abc01{ }{  }a1b1diagnostic142")

args = ["", "a b", "[]", 'a"b', "end\\", "a\\\"b"]
script(f'ofn args {runner} "args" {" ".join(map(literal,args))};print args()[0];',
       "|".join(args))
large = "x" * 200000
script(f'ofn run {runner} "large";let a=run("{large}");print a[0];print a[1];',
       "o" * 200000 + "200001", "e" * 200000)
script(f'ofn close {runner} "close";print close("{large}")[0]==null;print 7;', "17")

cases = [
    ("ifn good(x){return x+1;}", "Success"),
    ("ifn bad(){let x=1;borrow x,r;return r;}", "Success"),
    ("bad();", "BadArgument"),
    ("ifn nested(){let a # 1;let x;borrow x,r;a[0]=r;return a;}", "Success"),
    ("nested();", "BadArgument"),
    ("let arr # 1;", "Success"),
    ("print arr[0]+(arr=3);", "NotValue"),
    ("ifn fail(){let x;return unknown;}", "Success"),
    ("fail();", "VariableNotFound"),
    ("fail();", "VariableNotFound"),
    ("print good(3);", "4Success"),
    ("return;", "BadStatement"),
    ("ifn jump(){break;}", "Success"),
    ("jump();", "BadStatement"),
    ("ifn duplicate(x,x){}", "Ilegal Statement"),
    ("good(1,);", "BadArgument"),
    ("good(;", "UnpairedParen"),
    ("good();", "BadArgument"),
    ("print missing==null;", "VariableNotFound"),
    ("let x=null;", "Success"),
    ("x();", "BadFunctionCall"),
    ("x=good;", "NotAssigner"),
    ("print null<1;", "NotCalcutalable"),
    ("x+=1;", "NotCalcutalable"),
    ("print x;", "nullSuccess"),
    ("print !null;", "NotCalcutalable"),
    ("print null+1;", "NotCalcutalable"),
    ("if null:print 1;", "NotBoolean"),
    ("borrow x,r;", "Success"),
    ("x=r;", "Success"),
    ("r();", "BadFunctionCall"),
    (f'ofn echo {runner} "echo";', "Success"),
    ('echo("a\\nb");', "BadArgument"),
    ("echo(null);", "BadArgument"),
    ('print echo("ok")[0];', "okSuccess"),
]
session = invoke([], "".join(line + "\n" for line, _ in cases) + "/exit\n")
actual = session.stdout.split(">>")[1:-1]
if len(actual) != len(cases) or session.stderr:
    raise AssertionError(session)
for (line, expected), output in zip(cases, actual):
    if output.strip() != expected:
        raise AssertionError((line, expected, output))
