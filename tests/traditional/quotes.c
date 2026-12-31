#define ARG(x) "x" 'x' x .
ARG("q")
ARG("a\b")
ARG(a\b)
ARG('c')
ARG('\'')
ARG("it\"s")
ARG(a"b)c"d)
ARG(\)
#define Q(x) "a 'x' b" 'a "x" b'
Q("z")
Q('z')
