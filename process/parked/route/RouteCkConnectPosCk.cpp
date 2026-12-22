/* Best 87.5% (order): only registers. The game compares $v0 with -1 (in $s1) and copies it to $s2 in the delay slot;
   ours copies it to $s1 first and has -1 in $s2. So "from" has a lower priority there than the constant.
   Tried: early returns, one condition, assignment in the condition, s8 / int, an inline getter, ROUTE_NEXT as an inline.
   Next idea: the same as in RouteCkToEm; PosToPosDis was solved by a return of its own in every branch. */

/* Is there a way between two places? */
int RouteCkConnectPosCk(tagVec* a, tagVec* b)
{
    int from = getNearPoint(a, 0, 0);
    if (from != -1) {
        int to = getNearPoint(b, 0, 0);
        if (to != -1) {
            return ROUTE_NEXT(from, to) != -1;
        }
    }
    return 0;
}
