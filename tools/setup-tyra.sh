#!/bin/sh
# Fetches the pinned Tyra engine and vclpp.
set -e
cd "$(dirname "$0")/.."
fetch() { # url commit dir
  [ -d "$3/.git" ] || git init -q "$3"
  git -C "$3" fetch -q --depth 1 "$1" "$2"
  git -C "$3" checkout -q FETCH_HEAD
}
fetch https://github.com/h4570/tyra b4be27a2f6f9bde4f3240cb3f3bfb70f18c1e050 tyra
fetch https://github.com/glampert/vclpp 95911cd3f6842978b403b6f3a9d1dbcdfe21f09e vclpp
git -C vclpp submodule update --init -q
make -C vclpp
chmod +x tyra/assets/vcl
ln -sf "$PWD/tyra/assets/vcl" vclpp/vcl
