#!/usr/bin/perl -pi
# native_varargs.pl FILE.ll...: calls to variadic functions through a fixed-argument type.
#
# VC6 code calls sprintf-like functions as ((int (*)(char*, char*, int))sub_5FCE14)(...), because
# that is what makes it match. On x86 the arguments land in the same place either way. On arm64
# variadic arguments go on the stack and fixed ones in registers, so the callee reads garbage.
# This gives such calls in clang's LLVM IR the callee's variadic type (Scripts/build_matched.sh).
#
# It also turns the vtables clang makes into external ones: Scripts/native_bind.py supplies the
# exe's table of that class, since a view declares only some of the slots.
BEGIN {
    for my $f (@ARGV) {
        open(my $h, '<', $f) or die "$f: $!";
        while (<$h>) {
            next unless /^(?:declare|define)\b.* @([\w.]+|"[^"]+")\((.*?)(?:, )?\.\.\.\)/;
            my ($n, $p) = ($1, $2);
            $fixed{$n} = $p eq '' ? 0 : 1 + ($p =~ tr/,//);
        }
    }
}
if (/^(.*\b(?:call|invoke) .*?)@([\w.]+|"[^"]+")\((.*)$/ && exists $fixed{$2}) {
    my ($head, $name, $rest) = ($1, $2, $3);
    if ($head !~ /\.\.\.\) $/) {
        my @t = $rest =~ /(?:^|, )(ptr|i\d+|double|float) /g;
        my $n = $fixed{$name};
        $_ = $head . '(' . join('', map { "$_, " } @t[0 .. $n - 1]) . "...) \@$name($rest\n" if @t >= $n;
    }
}
s/^(\@_ZTV(?!N10__cxxabiv1)[\w.\$]+) = (?!external).*?constant (\{ \[\d+ x ptr\] \}) .*$/$1 = external constant $2, align 8/;
s/ inrange\([^)]*\)//g if /_ZTV/;
