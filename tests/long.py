#!/usr/bin/env python3
"""Programs as other programs write them: thousands of cases, of `else if`, of terms, of things.
npkcee has to take them, get them right (each one's answer is 0) and not need a time that grows with
the square of their length. That's so with -g and warnings too, for as long as it's npkcee's own work.

    long.py [how many [seconds each]]
"""
import os, random, resource, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def programs(n):
    out = {}
    few = min(n, 3900)                                  # what's a tree and not a list has a limit
    out["cases"] = 'int f(int x){switch(x){'+''.join(f'case {i}:\n' for i in range(n))+' return 1; default: return 0;}} int main(void){return f(%d)+f(-1)-1;}'%(n-1)
    out["mixed"] = 'enum e{'+',\n'.join(f'E{i}' for i in range(n))+'}; int f(enum e x){switch(x){'+'\n'.join(f'case E{i}: return {i%99};' for i in random.Random(n).sample(range(n), n))+'} return 5;} int main(void){return f(7)-7;}'
    out["elseif"] = 'int f(int x){'+'else '.join(f'if(x=={i}) return {i%100};\n' for i in range(n))+' else return 5; return 9;} int main(void){return f(%d)-%d;}'%(n-1,(n-1)%100)
    out["sum"] = 'int f(int x){return '+'+'.join(f'(x^{i})\n' for i in range(few))+';} int main(void){return f(0)-%d;}'%(few*(few-1)//2)
    out["csum"] = 'int f(void){return '+'+'.join(f'{i}\n' for i in range(n))+';} int main(void){return f()-%d;}'%(n*(n-1)//2)
    out["ands"] = 'int f(int x){return '+'&&'.join(f'x!={i}\n' for i in range(few))+';} int main(void){return f(%d)+f(-1)-1;}'%(few-1)
    out["commas"] = 'int g; int main(void){ '+','.join(f'g+={i%3}\n' for i in range(few))+'; return g-%d;}'%sum(i%3 for i in range(few))
    out["string"] = 'char s[]='+'\n'.join('"abc"' for i in range(n))+'; int main(void){return sizeof s-1!=%d;}'%(3*n)
    out["init"] = 'int a[]={'+','.join(str(i) for i in range(n))+'}; int main(void){return a[%d]-%d;}'%(n-1,n-1)
    out["ternary"] = 'int f(int x){return '+':'.join(f'x=={i}?{i%100}\n' for i in range(few))+':7;} int main(void){return f(%d)-%d;}'%(few-1,(few-1)%100)
    out["shifts"] = 'int main(void){return (0'+''.join('\n|0' for i in range(n))+');}'
    out["ppif"] = '#if '+'+'.join('1' for i in range(n))+f' != {n}\n#error no\n#endif\nint main(void){{return 0;}}'
    out["stmts"] = 'int main(void){int x=0;'+'x++;\n'*n+f'return x-{n};}}'
    out["decls"] = '\n'.join(f'int v{i};' for i in range(n))+'\nint main(void){return v%d;}'%(n-1)
    out["members"] = 'struct S{'+'\n'.join(f'int v{i};' for i in range(n))+'} s;\nint main(void){return s.v%d;}'%(n-1)
    out["enum"] = 'enum E{'+',\n'.join(f'v{i}' for i in range(n))+'};\nint main(void){return v%d-%d;}'%(n-1,n-1)
    out["oneline"] = 'enum E{'+','.join(f'v{i}' for i in range(n))+'}; int f(int x){switch(x){'+' '.join(f'case {i}:' for i in range(n))+' return 1; default: return 0;}} int main(void){return v%d-%d+f(-1);}'%(n-1,n-1)
    out["labels"] = 'int main(void){goto l0;'+'\n'.join(f'l{i}: ;' for i in range(n))+'\nreturn 0;}'
    out["args"] = 'int f(int n,...){return n;} int main(void){return f(0'+''.join(f',{i}\n' for i in range(n))+');}'
    out["macro"] = '#define A0 1\n'+'\n'.join(f'#define A{i+1} A{i}' for i in range(n))+f'\nint main(void){{return A{n}-1;}}'
    out["strings"] = 'char *a[]={'+',\n'.join(f'"s{i}"' for i in range(n))+'}; int main(void){return a[7][1]-55;}'
    out["structs"] = 'struct p{int a;char*b;short c[2];} a[]={'+',\n'.join('{%d,"x%d",{%d,%d}}'%(i,i,i%7,i%9) for i in range(n))+'}; int main(void){return a[8].c[0]-1;}'
    out["desig"] = 'int a[]={'+',\n'.join(f'[{n-1-i}]={i}' for i in range(n))+'}; int main(void){return a[%d];}'%(n-1)
    order = random.Random(n).sample(range(n), n)
    out["shuffled"] = 'int a[]={'+',\n'.join(f'[{i}]={i}' for i in order+order[:n//2])+'}; int main(void){return a[%d]-%d;}'%(n//3,n//3)
    out["unions"] = 'struct{union{int i;double d;}u;int k;} a[]={'+',\n'.join(f'[{i}].u.d=1,[{i}].k={i},[{i}].u.i={i}' for i in order)+'}; int main(void){return a[%d].u.i-%d;}'%(n//3,n//3)
    out["ranges"] = 'int a[]={[0 ... %d]=-1,'%(n-1)+',\n'.join(f'[{i}]={i}' for i in order[:n//2])+'}; int main(void){return a[%d]-%d;}'%(order[0],order[0])
    out["bytes"] = 'unsigned char a[]={'+',\n'.join(', '.join(str((i+k)%256) for k in range(40)) for i in range(n))+'}; int main(void){return a[%d]!=%d;}'%(40*n-1,(n+38)%256)
    out["same"] = 'int f(const char*p){'+'\n'.join(f'if(p=="same") return {i%9};' for i in range(n//4))+' return 0;} int main(void){return f(0);}'
    out["pointers"] = 'int e[%d]; int *a[]={'%n+',\n'.join(f'[{i}]=&e[{i}]' for i in order)+'}; int main(void){return a[7]!=e+7;}'
    out["far"] = 'int a[]={[%d]=1}; int main(void){return a[%d]-1;}'%(n*1000,n*1000)
    out["prototypes"] = '\n'.join(f'struct t{i%99}; extern int f{i}(int,const char*,struct t{i%99}*);' for i in range(n))+'int main(void){return 0;}'
    out["funcs"] = '\n'.join(f'int f{i}(int x){{return x+{i};}}' for i in range(n))+'int main(void){return f3(1)-4;}'
    out["statics"] = '\n'.join(f'static int f{i}(int x){{return x+{i};}}' for i in range(n))+'int main(void){return f3(1)-4;}'
    out["inner"] = '\n'.join(f'int f{i}(int x){{static int n={i%7}; int g(int y){{return x+y;}} return g(n);}}' for i in range(n))+'int main(void){return f3(1)-4;}'
    out["locals"] = 'int main(void){'+'\n'.join(f'int v{i}={i%5};' for i in range(n))+'return v5;}'
    out["macros"] = '\n'.join(f'#define M{i} {i}' for i in range(n))+'\nint a[]={'+',\n'.join(f'M{i}' for i in range(n))+'}; int main(void){return a[3]-M3;}'
    out["ifdefs"] = '\n'.join(f'#ifdef M{i}\nint x{i};\n#endif' for i in range(n))+'\nint main(void){return 0;}'
    out["gotos"] = 'int f(int x){switch(x){'+'\n'.join(f'case {i*3}: goto l{i};' for i in range(n))+'}\n return 1;'+'\n'.join(f'l{i}: x+={i};' for i in range(n))+' return x;} int main(void){return f(1)-1;}'
    out["varargs"] = '#define E(...) __VA_ARGS__\nint a[]={E('+',\n'.join(str(i) for i in range(n))+')}; int main(void){return a[3]-3;}'
    out["records"] = '\n'.join(f'struct s{i}{{int a; struct s{i} *n;}};' for i in range(n))+'struct s5 x; int main(void){return x.a;}'
    out["calls"] = 'int g(int x){return x;} int main(void){int s=0;'+'\n'.join(f's+=g({i%3});' for i in range(n))+f'return s-{sum(i%3 for i in range(n))};}}'
    out["params"] = 'int f('+',\n'.join(f'int p{i}' for i in range(n))+'){return p5;} int main(void){return f(0'+''.join(f',{i%5}' for i in range(1,n))+');}'
    # What the warnings follow from step to step.
    out["frees"] = '#include <stdlib.h>\n#include <string.h>\nint main(void){'+'\n'.join(f'{{char *r=malloc({i%9+1}); if(!r) return 1; r[0]={i%7}; if(r[0]!={i%7}) abort(); free(r);}}' for i in range(n))+'return 0;}'
    out["freed"] = '#include <stdlib.h>\nint main(void){char *r;'+'\n'.join(f'r=malloc({i%9+1}); if(!r) return 1; r[0]={i%7}; if(r[0]!={i%7}) abort(); free(r);' for i in range(n))+'return 0;}'
    out["perhaps"] = 'int cond; int main(void){int x=0;'+'\n'.join(f'int a{i}; if(cond) a{i}={i}; if(cond) x+=a{i};' for i in range(n))+'return x;}'
    out["aims"] = 'int main(void){int v[16]={0},x=0,*p,*q;'+'\n'.join(f'p=v+{i%16}; *p=x; q=p; x+=*q;' for i in range(n))+'return x;}'
    out["prints"] = '#include <stdio.h>\nint main(void){char b[99]; int x=0;'+'\n'.join(f'snprintf(b,sizeof b,"%d %s\\n",{i%9},"x{i%99}"); x+=b[0]-\'0\';' for i in range(n))+f'return x!={sum(i%9 for i in range(n))};}}'
    out["cleanups"] = 'static int n; static void done(int *p){n+=*p;} static int f(int x){'+'\n'.join(f'{{__attribute__((cleanup(done))) int a=1; if(x=={i}) return 1;}}' for i in range(n))+f'return 0;}} int main(void){{return f(-1)+n-{n};}}'
    # An interpreter, at -O2: `goto *` in every one of its parts, to any other.
    k = min(n, 250)
    out["jumps -O2"] = 'long stack[99]; long f(const int *p){long a=0,b=1,*s=stack; const int *from=p; static void *const t[]={'+','.join(f'&&l{i}' for i in range(k))+'}; goto *t[*p++];\n'+'\n'.join(
        f'l{i}: ' + (f'a+=b*{i}; *s++=a; if(s>stack+90) s=stack;', f'b=*--s; if(s<stack+2) s=stack+9; a^=p-from;', f'if(a>{i}000) {{ a-=s[-1]; p+=*p&1; }}', f'{{ long c=a; a=b; b=c+{i}; }}')[i%4]+(' return a+b;' if i==k-1 else ' goto *t[*p++];') for i in range(k))
    out["jumps -O2"] += '}\nint main(void){static int p[1000]; for(int i=0;i<900;i++) p[i]=i*7%%%d; for(int i=900;i<1000;i++) p[i]=%d; long was=f(p), now=0; for(int i=0;i<9;i++){for(int k=0;k<99;k++) stack[k]=0; now=f(p); if(i==0) was=now;} return was!=now;}' % (k-1, k-1)
    out["lines"] = 'int main(void){int x=0;\n'+''.join(f'#line {i%90+1} "m{i%9}.y"\nx++;\n' for i in range(n))+f'return x-{n};}}'
    return out


def worked():
    """How long the programs that were run have worked, whatever else the machine does."""
    all_of_them = resource.getrusage(resource.RUSAGE_CHILDREN)
    return all_of_them.ru_utime + all_of_them.ru_stime


def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 3000
    limit = float(sys.argv[2]) if len(sys.argv) > 2 else 20
    wrong = 0
    with tempfile.TemporaryDirectory() as room:
        all_of_them = programs(n)
        for name, text in all_of_them.items():
            name, *options = name.split()
            path = f"{room}/{name}.c"
            open(path, "w").write(text)
            begin = worked()
            r = subprocess.run([f"{ROOT}/build/npkcee", "-w", *options, path, "-o", f"{room}/{name}"], capture_output=True, text=True)
            took = worked() - begin
            if r.returncode == 0:
                begin = worked()
                r = subprocess.run([f"{ROOT}/build/npkcee", "-g", "-Wall", "-Wextra", "-S", "-emit-llvm", *options, path, "-o", f"{room}/{name}.ll"], capture_output=True, text=True)
                took = max(took, worked() - begin)
            if r.returncode != 0:
                said = r.stderr[:300]
            else:
                code = subprocess.run([f"{room}/{name}"]).returncode
                said = "" if code == 0 else f"it answers {code}"
                if not said and took > limit:
                    said = f"it takes {took:.0f} seconds"
            if said:
                wrong += 1
                print(f"{name}: {said}")
    print(f"{len(all_of_them)} long programs, with {n} of something: {wrong} wrong")
    return wrong > 0


sys.exit(main())
