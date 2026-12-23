"""Shrink a maximum-subarray mismatch, preserving a nonempty array."""
from pathlib import Path
import argparse
from compare import compare, run

def encode(a):
    return str(len(a))+"\n"+" ".join(map(str,a))+"\n"

def shrink(a, fails):
    assert fails(a)
    changed = True
    while changed:
        changed = False
        for i in range(len(a)):
            smaller = a[:i]+a[i+1:]
            if smaller and fails(smaller):
                a=smaller
                changed=True
                break
        if changed:
            continue
        for i,x in enumerate(a):
            for y in (0, 1 if x>0 else -1, int(x/2)):
                if abs(y)>=abs(x):
                    continue
                smaller=a[:i]+[y]+a[i+1:]
                if fails(smaller):
                    a=smaller
                    changed=True
                    break
            if changed:
                break
    return a

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("run_dir",type=Path)
    args=parser.parse_args()
    directory=args.run_dir.resolve()
    tokens=list(map(int,(directory/"failure.in").read_text().split()))
    a=tokens[1:]
    assert tokens[0]==len(a) and a
    def fails(values):
        data=encode(values)
        expected=run(directory/"brute.exe",data)
        actual=run(directory/"fast.exe",data)
        return expected["status"]==0 and actual["status"]==0 and not compare(expected,actual)
    result=shrink(a,fails)
    with (directory/"reduced.in").open("x",encoding="utf8") as stream:
        stream.write(encode(result))
    print(encode(result),end="")
    print("oracle",run(directory/"brute.exe",encode(result))["stdout"].strip())
    print("candidate",run(directory/"fast.exe",encode(result))["stdout"].strip())

if __name__=="__main__":
    main()
