#!/usr/bin/env bash
# xdesk's rules (AGENTS.md), checked on every push before the builds:
#   layers   a module imports the standard library, mcpp-index's libraries (wlroots, wayland), base's
#            modules and specifications and its own: never xlings.* or Luban's
#   headers  a C header is read only in a package's native binding (modules/*/src/native: xkbcommon, pixman,
#            FreeType, HarfBuzz, wlroots' missing two), or in the window's sources (modules/window/src:
#            SDL, Dear ImGui and the pointer theme it carries); nowhere a preprocessor branch
#   layout   a package says what it is in a README.md beside its mcpp.toml; a README has at most 50 lines
#   privacy  nothing identifies a person (no personal paths or emails); `privacy-ok: <why>` for a line
#            that must
set -euo pipefail
cd "$(dirname "$0")/.."
fail=0

own="$(grep -rhoE '^export module [A-Za-z0-9_.]+' --include='*.cppm' --include='*.cpp' . | awk '{print $3}' | tr -d ';' | sort -u)"
while IFS=: read -r file line rest; do
  module="$(sed -E 's/^[[:space:]]*(export[[:space:]]+)?import[[:space:]]+([A-Za-z0-9_.:]+).*/\2/' <<<"$rest")"
  case "$module" in std|std.*|mcpplibs.*|nlohmann.*|compat.*|:*|wlroots|wlroots.*|freedesktop.*|opensal|opensal.*|openbus|openbus.*|luban.testkit*|luban.platform|luban.i18n|luban.telemetry|luban.xbus*) continue ;; esac
  grep -qxF "$module" <<<"$own" && continue
  echo "layers: $file:$line imports $module, which is not xdesk's, base's or mcpp-index's"; fail=1
done < <(grep -rnE --include='*.cpp' --include='*.cppm' '^[[:space:]]*(export[[:space:]]+)?import[[:space:]]+[A-Za-z0-9_.:]+;' . | grep -v '^\./target/')

bind='^\./((modules|apps)/[^/]+/src/native/|modules/window/src/)'
hits="$(grep -rnE --include='*.cpp' --include='*.cppm' --include='*.mm' '^[[:space:]]*#[[:space:]]*(include|if|ifdef|ifndef|elif|define)\b' . \
        | grep -v '^\./target/' | grep -vE "$bind" || true)"
if [[ -n "$hits" ]]; then echo "headers: a header or preprocessor branch outside the binding units:"; echo "$hits"; fail=1; fi

while IFS= read -r file; do
  dir="$(dirname "$file")"
  if ! git ls-files --error-unmatch "$dir/README.md" >/dev/null 2>&1; then echo "layout: $file: a package without a README.md that says what it is"; fail=1; fi
done < <(git ls-files 'mcpp.toml' '*/mcpp.toml' | grep -vE '(^|/)tests/')
while IFS= read -r file; do
  if (( $(wc -l < "$file") > 50 )); then echo "layout: $file has more than 50 lines"; fail=1; fi
done < <(git ls-files 'README.md' '*/README.md')

allowed_home='([a-z]|user|runner|xlings|you|alice|bob|carol|hm|me|demo|dev|example|vagrant|root|someone|USER|xtest|builder|ubuntu|ci|test|admin|<[^>]*>|\$[A-Za-z_{(]+)'
pat="(?<![A-Za-z0-9_./-])/home/(?!${allowed_home}/)[a-z][a-z0-9_-]*/|(?<![A-Za-z0-9_.-])/Users/(?!${allowed_home}/|Shared/)[A-Za-z][A-Za-z0-9_-]*/|[A-Za-z0-9._%+-]+@(gmail|qq|163|126|outlook|hotmail|yahoo|foxmail|icloud)\\.com"
hits="$(git ls-files -z | xargs -0 grep -nIP -- "$pat" 2>/dev/null | grep -v 'privacy-ok:' | grep -v '^tools/lint.sh:' || true)"
if [[ -n "$hits" ]]; then echo "privacy: these lines identify a person:"; echo "$hits"; fail=1; fi

[[ $fail == 0 ]] && echo "lint: PASS (layers, headers, layout, privacy)"
exit $fail
