# Test Report

| suite | case | input | expected | actual | result |
|---|---|---|---|---|---|
| unionfind | init5 | n=5 | true | true | PASS |
| unionfind | count5 | n=5 | 5 | 5 | PASS |
| unionfind | find0 | find(0) | 0 | 0 | PASS |
| unionfind | findNeg | find(-1) | -1 | -1 | PASS |
| unionfind | findPast | find(5) | -1 | -1 | PASS |
| unionfind | unite01 | 0,1 | true | true | PASS |
| unionfind | unite01again | 0,1 | false | false | PASS |
| unionfind | conn01 | 0,1 | true | true | PASS |
| unionfind | count4 | after 0-1 | 4 | 4 | PASS |
| unionfind | unite12 | 1,2 | true | true | PASS |
| unionfind | conn02 | 0,2 | true | true | PASS |
| unionfind | count3 | after 1-2 | 3 | 3 | PASS |
| unionfind | sameRoot | find(0)==find(2) | true | true | PASS |
| unionfind | unite23 | 2,3 | true | true | PASS |
| unionfind | unite34 | 3,4 | true | true | PASS |
| unionfind | chainRoot | find(4) | 0 | 0 | PASS |
| unionfind | chainSame | find(4)==find(0) | true | true | PASS |
| unionfind | count1 | after chain | 1 | 1 | PASS |
| unionfind | conn04 | 0,4 | true | true | PASS |
| unionfind | init0 | n=0 | true | true | PASS |
| unionfind | count0 | n=0 | 0 | 0 | PASS |
| unionfind | find0empty | find(0) | -1 | -1 | PASS |
| unionfind | unite00empty | 0,0 | false | false | PASS |
| unionfind | init1 | n=1 | true | true | PASS |
| unionfind | count1only | n=1 | 1 | 1 | PASS |
| unionfind | unite00one | 0,0 | false | false | PASS |
| unionfind | conn00one | 0,0 | true | true | PASS |
| unionfind | reject1025 | n=1025 | false | false | PASS |
| unionfind | rejectNeg | n=-1 | false | false | PASS |
| unionfind | accept1024 | n=1024 | true | true | PASS |
| unionfind | count1024 | n=1024 | 1024 | 1024 | PASS |
| unionfind | find1023 | find(1023) | 1023 | 1023 | PASS |
| unionfind | uniteInvalid | -1,0 | false | false | PASS |
| sort | empty | n=0 |  |  | PASS |
| sort | single | n=1 | 7 | 7 | PASS |
| sort | sorted | w=1,2,3,4 | 0,1,2,3 | 0,1,2,3 | PASS |
| sort | reverse | w=4,3,2,1 | 3,2,1,0 | 3,2,1,0 | PASS |
| sort | allEqual | w=7,7,7,7 | 3,1,4,2 | 3,1,4,2 | PASS |
| sort | duplicates | w=2,1,2,1,2,1 | 1,3,5,0,2,4 | 1,3,5,0,2,4 | PASS |
| sort | lcg200Mismatch | n=200 | -1 | -1 | PASS |
| sort | lcg200Equal | n=200 | true | true | PASS |
| sort | lcg1000Mismatch | n=1000 | -1 | -1 | PASS |
| sort | lcg1000Equal | n=1000 | true | true | PASS |

Total: 43, Passed: 43, Failed: 0
