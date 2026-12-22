root_dir=$(pwd)

# Vectorized tests use package `simd/archsimd`: they need Go 1.27+ for amd64 and GOEXPERIMENT=simd.
have_simd=0
if [ "$(go env GOARCH)" = "amd64" ] \
    && GOEXPERIMENT=simd go list -f '{{context.ReleaseTags}}' simd/archsimd 2>/dev/null \
        | grep -qw 'go1\.27'
then
    have_simd=1
fi

for f in $(find -name '*.re'); do
    grep -q 'func main' $f || continue # skip incomplete tests

    goexperiment="$GOEXPERIMENT"
    if grep -q '"simd/archsimd"' $f; then
        [ $have_simd -eq 1 ] || { echo "$f SKIP (no simd/archsimd)"; continue; }
        goexperiment=simd
    fi

    echo $f
    cd $(dirname $f)

    cat $(basename ${f%.re}.go) \
        | egrep -v 'warning: rule .*matches empty string \[-Wmatch-empty-string\]' \
        | egrep -v 'warning: tag .* degree of nondeterminism \[-Wnondeterministic-tags\]' \
        > x.go

    GOEXPERIMENT="$goexperiment" go run x.go >/dev/null || { echo "*** error ***"; exit 1; }

    rm -f x.go
    cd $root_dir
done

echo "All good."
