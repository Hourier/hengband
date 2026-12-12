# コミット

フォーマットは `.clang-format` に従う（CI は clang-format-18）。インクルードの並び順もこれで決まる。

コミット前に、`.github/scripts/` にある CI のチェックのうち変更に関係するものを手元で流す
（Windows では Git Bash で実行できる。`python3` が使えなければ `py` で実行する）。

この塊はサブシェルで実行する。失敗で終わっても、今開いているシェルは閉じない。

```bash
# upstream は本家 (hengband/hengband) を指すリモート名に読み替える。
# --merge-base は分岐点と作業ツリーを比べるので、まだコミットしていない変更も対象になる（新しいファイルは git add しておく）
(
status=0
if ! git rev-parse --verify --quiet upstream/develop >/dev/null; then
    echo "upstream/develop がありません" >&2
    exit 1
fi

# 一覧の取得に失敗したときは、空のまま続けない
cpp_list=$(mktemp)
if ! git diff -z --name-only --diff-filter=d --merge-base upstream/develop -- 'src/*.cpp' 'src/*.h' ':!src/external-lib' >"$cpp_list"; then
    echo "変更した C++ ファイルの一覧を取得できませんでした" >&2
    rm -f "$cpp_list"
    exit 1
fi
# 変更したファイルだけ整形する（check-cpp-format.sh は src/ 全体にかける）
# パスに空白があっても分割しないよう、NUL 区切りで渡す。整形に失敗しても後続の検査は続ける
while IFS= read -r -d '' file; do
    clang-format-18 -i "$file" || status=1
done <"$cpp_list"
rm -f "$cpp_list"

python3 .github/scripts/check-include-style.py || status=1
sh .github/scripts/check-test-registration.sh || status=1
python3 .github/scripts/check-vcxproj.py || status=1

# lib/ の JSON を変えたとき（check-json-format.sh は prettier を npm install -g して lib/ 全体にかける）
json_list=$(mktemp)
if ! git diff -z --name-only --diff-filter=d --merge-base upstream/develop -- 'lib/*.json' 'lib/*.jsonc' >"$json_list"; then
    echo "変更した JSON ファイルの一覧を取得できませんでした" >&2
    rm -f "$json_list"
    exit 1
fi
# どれかが失敗しても残りのファイルは検査し、失敗は最後の終了コードに残す
while IFS= read -r -d '' file; do
    npx prettier --check "$file" || status=1
done <"$json_list"
rm -f "$json_list"

exit "$status"
)
```

ほかに `check-newline.sh`、`check-bom.sh` がある。

整形は作業ツリーだけを書き換える。このコミットに入れるファイルだけを `git add` する。すでに索引へ入れていたファイルは、整形後にもう一度 `git add` する。索引が整形前のままだと、その内容がコミットされる。
`.clang-format` を変えるコミットでは、上の一覧に `.clang-format` は入らない。`sh .github/scripts/check-cpp-format.sh` を実行する。このスクリプトは `src/` の `.cpp` と `.h`（`src/external-lib/` を除く）を `clang-format-18 -i` で書き換える。実行後に `git diff` を見て、整形の結果を同じコミットに入れる。
コミットの前に `git diff --cached` で、索引に入っている内容を見る。

- コミットは 1 つの論理的な変更ごとに分け、各コミットが単独でビルドとテストを通るようにする。
  1 本の PR で複数段階のリファクタリングを行うときも、段階ごとにコミットを分ける。段階の順は `.claude/rules/modules.md` の「リファクタリングの手順」に従う。
- 件名は `[タグ] #<Issue 番号> 説明` の形（Issue が無ければ番号は省く）。説明は日本語・現在形で書く。
  - 主なタグ: `[Implement]`（機能追加。`[Add]` と `[Feature]` は表記揺れのため使わない）、`[Fix]`、`[Refactor]`、`[Chore]`、`[Doc]`、`[Test]`
  - `[Fix]` の件名は不具合の症状で止め、「〜を修正した」のようなタグと重複する語を付けない。
    例: `[Fix] #1234 武器匠で折れた武器を一度に複数修復できてしまう`
- 件名だけにせず本文を付ける。空行の後に「何がどうなっていたか（原因と症状）」、
  さらに空行の後に「どう直すか」を書く。
- AI との協業を示すクレジットは、本文の後さらに 1 行の空行を加えた後、作業した環境のツールに合わせて書く。
- 自作ブランチに対する PR への force-push は認められている。PR を出した後の修正も `git commit --fixup` と
  `git rebase --autosquash` で該当コミットに折り込み、`git push --force-with-lease` で反映してよい。
