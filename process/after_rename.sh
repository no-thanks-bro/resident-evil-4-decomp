#!/usr/bin/env bash
# For a lane whose rebase or landing stops because main has new names for members:
# puts the lane's work on top of main, with the new names. Then land again.
#
#   git show main:process/after_rename.sh > scratch/ar.sh; bash scratch/ar.sh .lanes/<N>
#
# The names are given to the state the lane began from and to the lane's own state; the difference of the two is the
# lane's work in the new names, one commit, and only that goes on top of main. The old state stays as the tag before-rename-<N>.
set -eu
cd "$1"
export TZ=UTC GIT_EDITOR=true
REF="${REF:-main}"; branch="$(git rev-parse --abbrev-ref HEAD)"
if [ -d "$(git rev-parse --git-path rebase-merge)" ]; then git rebase --abort; branch="$(git rev-parse --abbrev-ref HEAD)"; fi
case "$branch" in lane/*) ;; *) echo "not on the lane's branch"; exit 1 ;; esac
git add -A
git diff --cached --quiet || git commit -q -m "Work of this lane"
base="$(git merge-base main HEAD)"; own="$(git rev-parse HEAD)"
[ "$own" != "$base" ] || { git rebase -q main; echo "READY: nothing of its own, the lane is on main now"; exit 0; }
git tag -f "before-rename-${branch#lane/}" >/dev/null
msg="$(git log --reverse --format=%B "$base..HEAD" | grep -v '^Co-Authored-By' | sed '/^$/d')"
names() {
    mkdir -p scratch; git show "$REF:process/member_names.txt" >scratch/names.txt
    git show "$REF:tools/members.py" >tools/members.py
    if grep -q 'u8 field_0x15c_b\[4\];' include/model.h && ! git show "$REF:include/model.h" | grep -q field_0x15c_b; then
        # an array that became four members
        git show "$REF:include/model.h" >include/model.h
        grep -rlI 'field_0x15c_b' src process/parked | xargs -r sed -i -e 's/field_0x15c_b\[0\]/shadow_fade/g' \
            -e 's/field_0x15c_b\[1\]/field_0x15d/g' -e 's/field_0x15c_b\[2\]/overlay_kind/g' -e 's/field_0x15c_b\[3\]/field_0x15f/g'
    fi
    tools/dk.sh python3 tools/members.py --rename --done -f scratch/names.txt | grep -v ' uses in ' || true
}
back() { git checkout -qf "$branch"; echo "FAILED: the lane is as it was"; }
trap back ERR
git checkout -q --detach "$base"
names >/dev/null; git add -A; git commit -q --allow-empty -m "Names"; named="$(git rev-parse HEAD)"
git read-tree -u --reset "$own"
names; git add -A; git commit -q --allow-empty -m "$msg"
trap - ERR
git checkout -q -B "$branch"
if git rebase -q --onto main "$named"; then
    names; git add -A; git diff --cached --quiet || git commit -q --amend --no-edit
    echo "READY: $(git rev-list --count main..HEAD) commit on top of main, land again"
else
    echo "CONFLICT with another cause than names: resolve it, git add, git rebase --continue, land again"
fi
