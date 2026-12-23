# Keeping a public field journal

The optional exporter prepares one picture and one story per date. The renderer alone does not generate the journal. These instructions assume an existing set of source files on a trusted machine.

## Screens with Pip

The original installation uses a separate, layout-specific review process. It keeps safe dialogue visible and covers sensitive lines. This repository’s generic helper uses fixed masks. It cannot certify arbitrary screenshots. Review both panels, captions, alerts and any text near the bells before sharing. Only publish deliberately selected display dialogue. Never commit the raw local transcript.

## Prepare the originals outside Git

Pass a directory with two subdirectories to `--source`. Keep it outside the checkout. The directory names match the original installation.

- `screenshots/` contains PNGs named `DEVICE-YYYY-MM-DD_HH-MM-SS.png`. Use a consistent prefix. The exporter uses the last matching filename in lexical order. It expects an unfiltered, 1920 × 1080, 8-bit RGB image with a single IDAT chunk.
- `Captins Log/` contains `Captins_Log-Tideglass-0.0.N.md`. N counts calendar days from December 23, 2026, starting at 1.

Use the local calendar date of the capture source. Explicit dates also work for older entries.

```bash
day=$(date +%F)
python3 tools/daily.py prepare --date "$day" --source "$HOME/pi-mission"
python3 tools/daily.py review --date "$day"
cat "daily/$day/log.md"
```

Open the actual `screen.png` for that day. Inspect the entire image at full size. The tool covers the known status regions, strips metadata and checks the story for common sensitive patterns. A changed layout or an unexpected screen can defeat those precautions. Use a separate public copy of the inputs if changes are needed. Keep original records private.

## Publish only after review

Verify the destination, the staged changes and the author email configured for the repository. Use a private commit address. Copy the digest printed by review after confirming both files are safe.

```bash
git status --short
git diff --cached --stat
python3 tools/daily.py commit --date "$day" --approve REPLACE_WITH_REVIEW_DIGEST
git show --stat HEAD
git log --oneline origin/main..HEAD
git push origin main
```

The digest binds approval to the pair of files. The helper refuses an already committed date. It never pushes. Every file in earlier commits can remain accessible even if a later commit deletes it.
