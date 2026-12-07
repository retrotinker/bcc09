# tools.sh - sourced by the test scripts: the assembler, linker,
# librarian and binary utilities, from mc6809-tools
# (https://github.com/retrotinker/mc6809-tools), found on PATH or where
# $AS09, $LD09, $AR09, $OBJDUMP09 and $OBJCOPY09 name them (a name, or
# a path, relative or not); each variable is left holding its program's
# absolute path, for the scripts' links and commands

for t in AS09:as09 LD09:ld09 AR09:ar09 OBJDUMP09:objdump09 \
	 OBJCOPY09:objcopy09; do
	var=${t%%:*}
	eval "prog=\${$var:-${t#*:}}"
	path=$(command -v "$prog" 2>/dev/null)
	if [ -z "$path" ] || [ ! -x "$path" ]; then
		echo "$0: no $prog: the tests need mc6809-tools, from" \
		     "https://github.com/retrotinker/mc6809-tools (or set" \
		     "$var)" >&2
		exit 2
	fi
	case $path in
	/*) ;;
	*) path=$(cd "$(dirname "$path")" && pwd)/$(basename "$path") ;;
	esac
	eval "$var=\$path"
done
unset t var prog path
