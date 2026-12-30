#!/bin/sh
# Publishes a toolchain build to the S3 bucket and records it as the one
# for the current commit. Run from the repository, with the bucket's
# credentials in the environment, and Certum's for signing the Windows one.
#
# Usage: tools/publish_toolchain.sh FILE KEY EXTENSION
#   FILE       the built archive
#   KEY        the name the commit lists it under, such as linux-x86_64.tar.xz
#   EXTENSION  the archive's file extension, such as tar.xz
set -eu

file="$1"
key="$2"
ext="$3"

endpoint="${S3_ENDPOINT:-https://fsn1.your-objectstorage.com}"
bucket="s3://starhaven/papermario-dx"

is_published() {
  aws s3api head-object --bucket starhaven --key "papermario-dx/toolchains/$1.$ext" --endpoint-url "$endpoint" >/dev/null 2>&1
}

hash=$(sha256sum "$file" | cut -d' ' -f1)
if [ "$key" = windows ]; then
  # Signing changes the hash every time, so reuse the last signed archive.
  record="$bucket/signed/$hash"
  hash=$(aws s3 cp "$record" - --endpoint-url "$endpoint" 2>/dev/null || true)
  if [ -z "$hash" ] || ! is_published "$hash"; then
    work=$(mktemp -d -p "$PWD")
    trap 'rm -rf "$work"' EXIT
    unzip -q "$file" -d "$work"
    file="$work/signed.zip"
    (
      cd "$work"
      find . -name '*.exe' -o -name '*.dll' -o -name '*.pyd' -o -name '*.so' | while read -r binary; do
        osslsigncode extract-signature -in "$binary" -out signature >/dev/null 2>&1 || echo "$binary"
        rm -f signature
      done | xargs ssign
      zip -qr signed.zip papermario-dx-windows
    )
    hash=$(sha256sum "$file" | cut -d' ' -f1)
  fi
fi
# A toolchain that hasn't changed since the last commit is stored once.
if ! is_published "$hash"; then
  aws s3 cp "$file" "$bucket/toolchains/$hash.$ext" --endpoint-url "$endpoint"
fi
if [ "$key" = windows ]; then
  echo "$hash" | aws s3 cp - "$record" --endpoint-url "$endpoint"
fi
# For a tag, the pipeline's revision is the tag rather than the commit it
# points at.
commit=$(git rev-parse HEAD)
echo "$hash" | aws s3 cp - "$bucket/commits/$commit/$key" --endpoint-url "$endpoint"
echo "Published $key for $commit as $hash"
