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
| util | dynSize | 3 | 3 | 3 | PASS |
| util | dynAt1 | 1 | 1 | 1 | PASS |
| util | dynPop | 2 | 2 | 2 | PASS |
| util | dynSize2 | 2 | 2 | 2 | PASS |
| util | dynCopy | 3 | 3 | 3 | PASS |
| util | dynClear | empty | true | true | PASS |
| util | stackTop | 2 | 2 | 2 | PASS |
| util | stackPop | 2 | 2 | 2 | PASS |
| util | stackPop2 | 1 | 1 | 1 | PASS |
| util | stackEmpty | true | true | true | PASS |
| util | queueSize | 20 | 20 | 20 | PASS |
| util | queueFront | 0 | 0 | 0 | PASS |
| util | queueOrder | 0..19 | true | true | PASS |
| util | queueEmpty | true | true | true | PASS |
| util | rngSame | seed 42 | true | true | PASS |
| util | rngRange | 0..9 | true | true | PASS |
| util | rngShuffle | same seed | true | true | PASS |
| util | absNeg | -3 | 3 | 3 | PASS |
| util | minOf | 2,5 | 2 | 2 | PASS |
| util | maxOf | 2,5 | 5 | 5 | PASS |
| util | swapX | 9 | 9 | 9 | PASS |
| util | swapY | 1 | 1 | 1 | PASS |
| util | heapKey1 | 1 | 1 | 1 | PASS |
| util | heapId1 | tie smaller id | 2 | 2 | PASS |
| util | heapKey2 | 1 | 1 | 1 | PASS |
| util | heapId2 | 9 | 9 | 9 | PASS |
| util | heap1000 | sorted keys | true | true | PASS |
| util | heapEmpty | done | true | true | PASS |
| util | heapCompares | tracked | true | true | PASS |
| graph | addV0 | A | 0 | 0 | PASS |
| graph | addV3 | D | 3 | 3 | PASS |
| graph | addE0 | 0-1 w4 | 0 | 0 | PASS |
| graph | addE1 | 1-2 w2 | 1 | 1 | PASS |
| graph | addE2 | 0-2 w7 | 2 | 2 | PASS |
| graph | addE3 | 2>3 w5 | 3 | 3 | PASS |
| graph | vCount | 4 vertices | 4 | 4 | PASS |
| graph | eCount | 4 edges | 4 | 4 | PASS |
| graph | degree0 | v0 | 2 | 2 | PASS |
| graph | degree2 | v2 | 3 | 3 | PASS |
| graph | degree3 | v3 directed in | 1 | 1 | PASS |
| graph | outDeg2 | v2 | 3 | 3 | PASS |
| graph | inDeg2 | v2 | 2 | 2 | PASS |
| graph | inDeg3 | v3 | 1 | 1 | PASS |
| graph | outDeg3 | v3 | 0 | 0 | PASS |
| graph | adjCount0 | v0 | 2 | 2 | PASS |
| graph | adjCount3 | directed not at target | 0 | 0 | PASS |
| graph | adjOrder0 | adjEdge(0,0) | 0 | 0 | PASS |
| graph | adjOrder1 | adjEdge(0,1) | 2 | 2 | PASS |
| graph | adjBad | adjEdge(0,5) | -1 | -1 | PASS |
| graph | other01 | other(0,0) | 1 | 1 | PASS |
| graph | other10 | other(0,1) | 0 | 0 | PASS |
| graph | otherNone | other(0,3) | -1 | -1 | PASS |
| graph | badEdge | to=9 | -1 | -1 | PASS |
| graph | selfLoop | 0-0 | -1 | -1 | PASS |
| graph | edgeCountSame | after rejects | 4 | 4 | PASS |
| graph | matrix01 | m[0][1] | 4 | 4 | PASS |
| graph | matrix10 | m[1][0] | 4 | 4 | PASS |
| graph | matrix23 | m[2][3] | 5 | 5 | PASS |
| graph | matrix32 | m[3][2] none | true | true | PASS |
| graph | matrix03 | m[0][3] none | true | true | PASS |
| graph | edgeListN | count | 4 | 4 | PASS |
| graph | edgeListFrom | e3 from | 2 | 2 | PASS |
| graph | edgeListTo | e3 to | 3 | 3 | PASS |
| graph | edgeListW | e3 weight | 5 | 5 | PASS |
| graph | cwVertexKept | skip v1 | 4 | 4 | PASS |
| graph | cwEdges | skip v1 | 2 | 2 | PASS |
| graph | cwRenumber | old e2 is new e0 weight | 7 | 7 | PASS |
| graph | cwIsolated | v1 degree | 0 | 0 | PASS |
| graph | cwSkipEdge | skip e2 | 3 | 3 | PASS |
| graph | cwNone | skip nothing | 4 | 4 | PASS |
| graph | vertexCap | 17th vertex | -1 | -1 | PASS |
| graph | edgeCap | 33rd edge | -1 | -1 | PASS |
| graph | edgeCount32 | full | 32 | 32 | PASS |
| graph | initReset | after init | 0 | 0 | PASS |
| trace | size2 | 2 appends | 2 | 2 | PASS |
| trace | kind | at(0).kind | 1 | 1 | PASS |
| trace | fieldC | at(0).c | 3 | 3 | PASS |
| trace | text | at(1).text | b | b | PASS |
| trace | recordOff | no append | 2 | 2 | PASS |
| trace | clear | size | 0 | 0 | PASS |
| trace | capSize | 2001 appends | 2000 | 2000 | PASS |
| trace | overflow | flag | true | true | PASS |
| score | capEven | ref 10 | 17 | 17 | PASS |
| score | capOdd | ref 7 | 13 | 13 | PASS |
| score | route3 | cost 10 | 3 | 3 | PASS |
| score | route2 | cost 12 | 2 | 2 | PASS |
| score | route1 | cost 13 | 1 | 1 | PASS |
| score | routeInvalid | invalid | 0 | 0 | PASS |
| score | mistakes1 | count | 1 | 1 | PASS |
| score | mistakeHeat | penalty 1 | 1 | 1 | PASS |
| score | route2mistake | cost 10, 1 mistake | 2 | 2 | PASS |
| score | route1mistakes | cost 10, 2 mistakes | 1 | 1 | PASS |
| score | routeFailed | heat=capacity | true | true | PASS |
| score | routeFailedStars | failed | 0 | 0 | PASS |
| score | sel3 | 0 mistakes | 3 | 3 | PASS |
| score | sel2 | 1 mistake | 2 | 2 | PASS |
| score | sel1 | 2 mistakes | 1 | 1 | PASS |
| score | selFailed | 3 of 3 | true | true | PASS |
| score | sel0 | failed | 0 | 0 | PASS |
| score | selNoHeat | selection heat | 0 | 0 | PASS |
| view | vertexCount | cleared | 0 | 0 | PASS |
| view | status | cleared | 0 | 0 | PASS |
| view | lineCount | cleared | 0 | 0 | PASS |
| view | highlight | cleared | -1 | -1 | PASS |
| view | message | cleared |  |  | PASS |
| json | parseOk | mixed object | true | true | PASS |
| json | rootType | object | 5 | 5 | PASS |
| json | getInt | a | 1 | 1 | PASS |
| json | getNeg | b | -2 | -2 | PASS |
| json | getDefault | missing | 99 | 99 | PASS |
| json | getString | s | hi | hi | PASS |
| json | getStringDef | missing | none | none | PASS |
| json | getTrue | t | true | true | PASS |
| json | getFalse | f | false | false | PASS |
| json | getBoolDef | missing | true | true | PASS |
| json | hasNull | n | true | true | PASS |
| json | nullType | n | 0 | 0 | PASS |
| json | hasMissing | zzz | false | false | PASS |
| json | arrayCount | arr | 3 | 3 | PASS |
| json | arrayAt | arr[1] | 20 | 20 | PASS |
| json | arrayAtOut | arr[5] | -1 | -1 | PASS |
| json | nested | o.x | 7 | 7 | PASS |
| json | getIntOnArray | arr.x | 5 | 5 | PASS |
| json | emptyObj | {} | true | true | PASS |
| json | emptyArr | [] | 0 | 0 | PASS |
| json | negative | -12 | true | true | PASS |
| json | negativeVal | -12 | -12 | -12 | PASS |
| json | escape | a\"b | true | true | PASS |
| json | escapeVal | a\"b | a"b | a"b | PASS |
| json | bom | BOM then object | true | true | PASS |
| json | bomVal | a | 1 | 1 | PASS |
| json | badValue | {"a": } | false | false | PASS |
| json | badValue | message | unexpected character | unexpected character | PASS |
| json | badValue | position | 6 | 6 | PASS |
| json | unclosedArray | [1, 2 | false | false | PASS |
| json | unclosedArray | message | expected , or ] | expected , or ] | PASS |
| json | unclosedArray | position | 5 | 5 | PASS |
| json | unclosedString | {"a": "abc | false | false | PASS |
| json | unclosedString | message | unterminated string | unterminated string | PASS |
| json | unclosedString | position | 10 | 10 | PASS |
| json | decimal | [1.5] | false | false | PASS |
| json | decimal | message | only integers are supported | only integers are supported | PASS |
| json | decimal | position | 2 | 2 | PASS |
| json | empty |  | false | false | PASS |
| json | empty | message | unexpected end of text | unexpected end of text | PASS |
| json | empty | position | 0 | 0 | PASS |
| json | extra | 1 2 | false | false | PASS |
| json | extra | message | extra text after value | extra text after value | PASS |
| json | extra | position | 2 | 2 | PASS |
| json | trailingComma | [1,] | false | false | PASS |
| json | trailingComma | message | unexpected character | unexpected character | PASS |
| json | trailingComma | position | 3 | 3 | PASS |
| json | missingColon | {"a" 1} | false | false | PASS |
| json | missingColon | message | expected : | expected : | PASS |
| json | missingColon | position | 5 | 5 | PASS |
| json | trailingKey | {"a":1,} | false | false | PASS |
| json | trailingKey | message | expected a quoted key | expected a quoted key | PASS |
| json | trailingKey | position | 7 | 7 | PASS |
| json | bigNumber | 1234567890 | false | false | PASS |
| json | bigNumber | message | number too large | number too large | PASS |
| json | badLiteral | tru | false | false | PASS |
| json | badLiteral | message | bad literal | bad literal | PASS |
| json | badLiteral | position | 0 | 0 | PASS |
| json | tooDeep | [[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[[ | false | false | PASS |
| json | tooDeep | message | nesting too deep | nesting too deep | PASS |
| level | loadOk | good level | true | true | PASS |
| level | title | title | Map | Map | PASS |
| level | stageCount | stages | 1 | 1 | PASS |
| level | vertexCount | vertices | 3 | 3 | PASS |
| level | edgeCount | edges | 2 | 2 | PASS |
| level | mode | selection | 1 | 1 | PASS |
| level | budget | 3 | 3 | 3 | PASS |
| level | penaltyDefault | 1 | 1 | 1 | PASS |
| level | weightDefault | e0 | 4 | 4 | PASS |
| level | heatDefault | e0 heat from weight 4 | 4 | 4 | PASS |
| level | heatNegative | e1 heat from weight -3 | 3 | 3 | PASS |
| level | directed | e1 | true | true | PASS |
| level | undirectedDefault | e0 | false | false | PASS |
| level | sourceDefault | none | -1 | -1 | PASS |
| level | expectedValue | 2 | 2 | 2 | PASS |
| level | expectedText | two | two | two | PASS |
| level | listCount | 2 | 2 | 2 | PASS |
| level | listItem | list[1] | 1 | 1 | PASS |
| level | selectionCapacity | no capacity | 0 | 0 | PASS |
| level | routeOk | route level | true | true | PASS |
| level | routeCapacity | ref 10 | 17 | 17 | PASS |
| level | unknownIgnored | extra field | true | true | PASS |
| level | describe | mentions title | true | true | PASS |
| level | notFound | act 2 | false | false | PASS |
| level | notFoundMsg | message | true | true | PASS |
| level | badJson | load fails | false | false | PASS |
| level | badJson | json error | true | true | PASS |
| level | noLevels | load fails | false | false | PASS |
| level | noLevels | missing levels array | true | true | PASS |
| level | noTitle | load fails | false | false | PASS |
| level | noTitle | missing title | true | true | PASS |
| level | badMode | load fails | false | false | PASS |
| level | badMode | scoreMode | true | true | PASS |
| level | noStages | load fails | false | false | PASS |
| level | noStages | stages | true | true | PASS |
| level | noGraph | load fails | false | false | PASS |
| level | noGraph | missing graph | true | true | PASS |
| level | badEdge | load fails | false | false | PASS |
| level | badEdge | bad edge | true | true | PASS |
| level | noExpected | load fails | false | false | PASS |
| level | noExpected | missing expected | true | true | PASS |
| level | badChar | load fails | false | false | PASS |
| level | badChar | font cannot draw | true | true | PASS |
| level | badSource | load fails | false | false | PASS |
| level | badSource | not a vertex | true | true | PASS |
| level | fileLoad | data/levels/act1.json | true | true | PASS |
| level | fileVertices | 5 vertices | 5 | 5 | PASS |
| level | fileValue | degree of C | 3 | 3 | PASS |
| level | fileList | 3 neighbours | 3 | 3 | PASS |
| level | fileMissing | act9 | false | false | PASS |
| level | fileMissingMsg | message | true | true | PASS |
| algoA | bfsG1Error | source 0 | 0 | 0 | PASS |
| algoA | bfsG1Count | source 0 | 5 | 5 | PASS |
| algoA | bfsG1Order | source 0 | 0,1,2,3,4 | 0,1,2,3,4 | PASS |
| algoA | bfsG1Dist | source 0 | 0,1,1,2,3 | 0,1,1,2,3 | PASS |
| algoA | bfsG1Parent1 | v1 | 0 | 0 | PASS |
| algoA | bfsG1Parent2 | v2 | 0 | 0 | PASS |
| algoA | bfsG1Parent3 | v3 | 1 | 1 | PASS |
| algoA | bfsG1Parent4 | v4 | 3 | 3 | PASS |
| algoA | bfsG1Valid | validator | true | true | PASS |
| algoA | bfsTraceEnq | G1 | 5 | 5 | PASS |
| algoA | bfsTraceDeq | G1 | 5 | 5 | PASS |
| algoA | dfsG1Order | source 0 | 0,1,3,2,4 | 0,1,3,2,4 | PASS |
| algoA | dfsG1Dist | source 0 | 0,1,3,2,3 | 0,1,3,2,3 | PASS |
| algoA | dfsG1Parent1 | v1 | 0 | 0 | PASS |
| algoA | dfsG1Parent3 | v3 | 1 | 1 | PASS |
| algoA | dfsG1Parent2 | v2 | 3 | 3 | PASS |
| algoA | dfsG1Parent4 | v4 | 3 | 3 | PASS |
| algoA | dfsG1Valid | validator | true | true | PASS |
| algoA | dfsRecG1Order | source 0 | 0,1,3,2,4 | 0,1,3,2,4 | PASS |
| algoA | dfsRecG1Dist | source 0 | 0,1,3,2,3 | 0,1,3,2,3 | PASS |
| algoA | dfsRecG1Parent1 | v1 | 0 | 0 | PASS |
| algoA | dfsRecG1Parent3 | v3 | 1 | 1 | PASS |
| algoA | dfsRecG1Parent2 | v2 | 3 | 3 | PASS |
| algoA | dfsRecG1Parent4 | v4 | 3 | 3 | PASS |
| algoA | dfsRecG1Valid | validator | true | true | PASS |
| algoA | dfsSameOrder | iterative vs recursive | true | true | PASS |
| algoA | dfsSameParent | iterative vs recursive | true | true | PASS |
| algoA | dfsSameDist | iterative vs recursive | true | true | PASS |
| algoA | bfsQuietOrder | record off | 0,1,2,3,4 | 0,1,2,3,4 | PASS |
| algoA | bfsQuietDist | record off | 0,1,1,2,3 | 0,1,1,2,3 | PASS |
| algoA | bfsQuietSize | record off | 0 | 0 | PASS |
| algoA | bfsQuietValid | validator | true | true | PASS |
| algoA | bfsIsolatedCount | 6 vertices | 5 | 5 | PASS |
| algoA | bfsIsolatedDist5 | v5 | -1 | -1 | PASS |
| algoA | bfsIsolatedValid | validator | true | true | PASS |
| algoA | bfsSingleOrder | single vertex | 0 | 0 | PASS |
| algoA | bfsSingleDist | single vertex | 0 | 0 | PASS |
| algoA | bfsSingleValid | validator | true | true | PASS |
| algoA | dfsSingleOrder | single vertex | 0 | 0 | PASS |
| algoA | dfsSingleValid | validator | true | true | PASS |
| algoA | bfsBadSourceNeg | -1 | 1 | 1 | PASS |
| algoA | bfsBadSourceHigh | 99 | 1 | 1 | PASS |
| algoA | dfsBadSourceNeg | -1 | 1 | 1 | PASS |
| algoA | dfsBadSourceHigh | 99 | 1 | 1 | PASS |
| algoA | dfsRecBadSourceNeg | -1 | 1 | 1 | PASS |
| algoA | dfsRecBadSourceHigh | 99 | 1 | 1 | PASS |
| algoA | bfsDirFrom1Count | source 1 | 1 | 1 | PASS |
| algoA | bfsDirFrom1Dist1 | v1 | 0 | 0 | PASS |
| algoA | bfsDirFrom1Dist0 | v0 | -1 | -1 | PASS |
| algoA | bfsDirFrom1Valid | validator | true | true | PASS |
| algoA | bfsDirFrom0Order | source 0 | 0,1,2,3 | 0,1,2,3 | PASS |
| algoA | bfsDirFrom0Dist1 | v1 | 1 | 1 | PASS |
| algoA | bfsDirFrom0Dist3 | v3 | 2 | 2 | PASS |
| algoA | bfsDirFrom0Valid | validator | true | true | PASS |
| algoA | compError | 7 vertices | 0 | 0 | PASS |
| algoA | compCount | 7 vertices | 4 | 4 | PASS |
| algoA | compIds | 7 vertices | 0,0,0,1,1,2,3 | 0,0,0,1,1,2,3 | PASS |
| algoA | compValid | validator | true | true | PASS |
| algoA | compDirected | 0>1 | 1 | 1 | PASS |
| algoA | cycleTreeError | tree | 0 | 0 | PASS |
| algoA | cycleTreeFlag | tree | false | false | PASS |
| algoA | cycleTreeWitness | tree | -1 | -1 | PASS |
| algoA | cycleTreeValid | validator | true | true | PASS |
| algoA | cycleTriangleFlag | triangle | true | true | PASS |
| algoA | cycleTriangleWitness | triangle | 2 | 2 | PASS |
| algoA | cycleTriangleValid | validator | true | true | PASS |
| algoA | cycleParallelFlag | parallel | true | true | PASS |
| algoA | cycleParallelWitness | parallel | 1 | 1 | PASS |
| algoA | cycleParallelValid | validator | true | true | PASS |
| algoA | cycleDirected | 0>1 | 1 | 1 | PASS |
| algoA | bfError | source 0 | 0 | 0 | PASS |
| algoA | bfDist | source 0 | 0,6,2,5 | 0,6,2,5 | PASS |
| algoA | bfParent2 | v2 | 1 | 1 | PASS |
| algoA | bfNoCycle | source 0 | false | false | PASS |
| algoA | bfValid | validator | true | true | PASS |
| algoA | bfPathCount | target 3 | 4 | 4 | PASS |
| algoA | bfPath | target 3 | 0,1,2,3 | 0,1,2,3 | PASS |
| algoA | bfPathBadNeg | target -1 | -1 | -1 | PASS |
| algoA | bfPathBadHigh | target 99 | -1 | -1 | PASS |
| algoA | bfNegativeFlag | source 0 | true | true | PASS |
| algoA | bfNegativeVertex | source 0 | true | true | PASS |
| algoA | bfNegativeValid | validator | true | true | PASS |
| algoA | bfNegativePath | target 1 | 0 | 0 | PASS |
| algoA | bfUnreachableFlag | source 0 | false | false | PASS |
| algoA | bfUnreachableDist1 | v1 | 2 | 2 | PASS |
| algoA | bfUnreachableDist2 | v2 | 1000000000 | 1000000000 | PASS |
| algoA | bfUnreachableDist3 | v3 | 1000000000 | 1000000000 | PASS |
| algoA | bfUnreachableValid | validator | true | true | PASS |
| algoA | bfUnreachablePath | target 2 | 0 | 0 | PASS |
| algoA | bfPassCount | chain | 2 | 2 | PASS |
| algoA | bfChainValid | validator | true | true | PASS |
| algoA | bfBadSourceNeg | -1 | 1 | 1 | PASS |
| algoA | bfBadSourceHigh | 99 | 1 | 1 | PASS |
| algoA | kahnError | DAG | 0 | 0 | PASS |
| algoA | kahnOrder | DAG | 4,5,2,0,3,1 | 4,5,2,0,3,1 | PASS |
| algoA | kahnNoCycle | DAG | false | false | PASS |
| algoA | kahnDagValid | validator | true | true | PASS |
| algoA | kahnCycleFlag | cycle | true | true | PASS |
| algoA | kahnCycleOrder | cycle | 3 | 3 | PASS |
| algoA | kahnCycleLeft | cycle | 0,1,2 | 0,1,2 | PASS |
| algoA | kahnCycleValid | validator | true | true | PASS |
| algoA | kahnUndirected | 0-1 | 1 | 1 | PASS |
| algoA | bip4Error | 4-cycle | 0 | 0 | PASS |
| algoA | bip4Flag | 4-cycle | true | true | PASS |
| algoA | bip4Color | 4-cycle | 0,1,0,1 | 0,1,0,1 | PASS |
| algoA | bip4Valid | validator | true | true | PASS |
| algoA | bipPathFlag | path | true | true | PASS |
| algoA | bipPathColor | path | 0,1,0 | 0,1,0 | PASS |
| algoA | bipPathValid | validator | true | true | PASS |
| algoA | bipTriangleFlag | triangle | false | false | PASS |
| algoA | bipTriangleEdge | triangle | 1 | 1 | PASS |
| algoA | bipTriangleLen | triangle | 3 | 3 | PASS |
| algoA | bipTriangleValid | validator | true | true | PASS |
| algoA | bipTrianglePlusFlag | triangle+edge | false | false | PASS |
| algoA | bipTrianglePlusEdge | triangle+edge | 1 | 1 | PASS |
| algoA | bipTrianglePlusValid | validator | true | true | PASS |
| algoA | bipIsolatedFlag | isolated+edge | true | true | PASS |
| algoA | bipIsolatedColors | v3 vs v4 | true | true | PASS |
| algoA | bipIsolatedValid | validator | true | true | PASS |
| algoA | bipDirected | 0>1 | 1 | 1 | PASS |
| algoA | rejectTraversalEdge | fake parent edge | false | false | PASS |
| algoA | rejectTraversalRepeat | repeat order | false | false | PASS |
| algoA | rejectPathDist | dist 2=3 | false | false | PASS |
| algoA | rejectTopoOrder | reorder 2 3 | false | false | PASS |
| algoA | rejectBipColor | same color | false | false | PASS |
| algoA | rejectCycleFlag | flip cycle | false | false | PASS |
| algoA | rejectCompCount | count 5 | false | false | PASS |
| algoB | kruskalK1Error | K1 | 0 | 0 | PASS |
| algoB | kruskalK1EdgeCount | K1 | 4 | 4 | PASS |
| algoB | kruskalK1Edges | K1 | 1,2,5,3 | 1,2,5,3 | PASS |
| algoB | kruskalK1Total | K1 | 11 | 11 | PASS |
| algoB | kruskalK1Connected | K1 | true | true | PASS |
| algoB | kruskalK1Components | K1 | 1 | 1 | PASS |
| algoB | kruskalK1Accepts | K1 | 4 | 4 | PASS |
| algoB | kruskalK1Rejects | K1 | 2 | 2 | PASS |
| algoB | kruskalK1Unions | K1 | 4 | 4 | PASS |
| algoB | kruskalK1Valid | validator | true | true | PASS |
| algoB | kruskalK1QuietEdges | record off | 1,2,5,3 | 1,2,5,3 | PASS |
| algoB | kruskalK1QuietSize | record off | 0 | 0 | PASS |
| algoB | kruskalK1QuietValid | validator | true | true | PASS |
| algoB | kruskalTriangleCount | triangle | 2 | 2 | PASS |
| algoB | kruskalTriangleEdges | triangle | 0,1 | 0,1 | PASS |
| algoB | kruskalTriangleTotal | triangle | 2 | 2 | PASS |
| algoB | kruskalTriangleRejects | triangle | 1 | 1 | PASS |
| algoB | kruskalTriangleValid | validator | true | true | PASS |
| algoB | kruskalDiscCount | two parts | 3 | 3 | PASS |
| algoB | kruskalDiscEdges | two parts | 1,2,0 | 1,2,0 | PASS |
| algoB | kruskalDiscTotal | two parts | 6 | 6 | PASS |
| algoB | kruskalDiscConnected | two parts | false | false | PASS |
| algoB | kruskalDiscComponents | two parts | 2 | 2 | PASS |
| algoB | kruskalDiscValid | validator | true | true | PASS |
| algoB | kruskalSingleError | single | 0 | 0 | PASS |
| algoB | kruskalSingleCount | single | 0 | 0 | PASS |
| algoB | kruskalSingleTotal | single | 0 | 0 | PASS |
| algoB | kruskalSingleConnected | single | true | true | PASS |
| algoB | kruskalSingleValid | validator | true | true | PASS |
| algoB | kruskalDirected | 0>1 | 1 | 1 | PASS |
| algoB | primK1Error | start 0 | 0 | 0 | PASS |
| algoB | primK1EdgeCount | start 0 | 4 | 4 | PASS |
| algoB | primK1Edges | start 0 | 1,2,3,5 | 1,2,3,5 | PASS |
| algoB | primK1Total | start 0 | 11 | 11 | PASS |
| algoB | primK1Connected | start 0 | true | true | PASS |
| algoB | primK1Components | start 0 | 1 | 1 | PASS |
| algoB | primK1Accepts | start 0 | 4 | 4 | PASS |
| algoB | primK1Rejects | start 0 | 2 | 2 | PASS |
| algoB | primK1Discovers | start 0 | 5 | 5 | PASS |
| algoB | primK1Valid | validator | true | true | PASS |
| algoB | primK1QuietEdges | record off | 1,2,3,5 | 1,2,3,5 | PASS |
| algoB | primK1QuietSize | record off | 0 | 0 | PASS |
| algoB | primK1QuietValid | validator | true | true | PASS |
| algoB | primTriangleCount | triangle | 2 | 2 | PASS |
| algoB | primTriangleTotal | triangle | 2 | 2 | PASS |
| algoB | primTriangleValid | validator | true | true | PASS |
| algoB | primDiscCount | two parts | 3 | 3 | PASS |
| algoB | primDiscEdges | two parts | 0,1,2 | 0,1,2 | PASS |
| algoB | primDiscTotal | two parts | 6 | 6 | PASS |
| algoB | primDiscConnected | two parts | false | false | PASS |
| algoB | primDiscComponents | two parts | 2 | 2 | PASS |
| algoB | primDiscValid | validator | true | true | PASS |
| algoB | primSingleError | single | 0 | 0 | PASS |
| algoB | primSingleCount | single | 0 | 0 | PASS |
| algoB | primSingleTotal | single | 0 | 0 | PASS |
| algoB | primSingleConnected | single | true | true | PASS |
| algoB | primSingleValid | validator | true | true | PASS |
| algoB | primBadStartNeg | -1 | 1 | 1 | PASS |
| algoB | primBadStartHigh | 99 | 1 | 1 | PASS |
| algoB | primDirected | 0>1 | 1 | 1 | PASS |
| algoB | bridgesPathError | path | 0 | 0 | PASS |
| algoB | bridgesPathCount | path | 3 | 3 | PASS |
| algoB | bridgesPathIds | path | 0,1,2 | 0,1,2 | PASS |
| algoB | bridgesPathArtCount | path | 2 | 2 | PASS |
| algoB | bridgesPathArt | path | 1,2 | 1,2 | PASS |
| algoB | bridgesPathDisc0 | path | 0 | 0 | PASS |
| algoB | bridgesPathValid | validator | true | true | PASS |
| algoB | bridgesTriangleCount | triangle | 0 | 0 | PASS |
| algoB | bridgesTriangleArtCount | triangle | 0 | 0 | PASS |
| algoB | bridgesTriangleValid | validator | true | true | PASS |
| algoB | bridgesTailCount | triangle+tail | 2 | 2 | PASS |
| algoB | bridgesTailIds | triangle+tail | 3,4 | 3,4 | PASS |
| algoB | bridgesTailArtCount | triangle+tail | 2 | 2 | PASS |
| algoB | bridgesTailArt | triangle+tail | 2,3 | 2,3 | PASS |
| algoB | bridgesTailValid | validator | true | true | PASS |
| algoB | bridgesParallelCount | parallel | 0 | 0 | PASS |
| algoB | bridgesParallelArtCount | parallel | 0 | 0 | PASS |
| algoB | bridgesParallelValid | validator | true | true | PASS |
| algoB | bridgesStarCount | star | 3 | 3 | PASS |
| algoB | bridgesStarIds | star | 0,1,2 | 0,1,2 | PASS |
| algoB | bridgesStarArtCount | star | 1 | 1 | PASS |
| algoB | bridgesStarArt | star | 0 | 0 | PASS |
| algoB | bridgesStarValid | validator | true | true | PASS |
| algoB | bridgesDiscCount | edge+triangle | 1 | 1 | PASS |
| algoB | bridgesDiscIds | edge+triangle | 0 | 0 | PASS |
| algoB | bridgesDiscArtCount | edge+triangle | 0 | 0 | PASS |
| algoB | bridgesDiscValid | validator | true | true | PASS |
| algoB | bridgesIsolatedCount | isolated+edge | 1 | 1 | PASS |
| algoB | bridgesIsolatedIds | isolated+edge | 0 | 0 | PASS |
| algoB | bridgesIsolatedDisc | isolated+edge | true | true | PASS |
| algoB | bridgesIsolatedValid | validator | true | true | PASS |
| algoB | bridgesDirected | 0>1 | 1 | 1 | PASS |
| algoB | flowN1Error | 0 to 3 | 0 | 0 | PASS |
| algoB | flowN1Max | 0 to 3 | 5 | 5 | PASS |
| algoB | flowN1Values | 0 to 3 | 3,2,1,2,3 | 3,2,1,2,3 | PASS |
| algoB | flowN1CutCount | 0 to 3 | 2 | 2 | PASS |
| algoB | flowN1Cuts | 0 to 3 | 0,1 | 0,1 | PASS |
| algoB | flowN1Reach0 | 0 to 3 | true | true | PASS |
| algoB | flowN1Reach1 | 0 to 3 | false | false | PASS |
| algoB | flowN1Reach2 | 0 to 3 | false | false | PASS |
| algoB | flowN1Reach3 | 0 to 3 | false | false | PASS |
| algoB | flowN1Augments | 0 to 3 | 3 | 3 | PASS |
| algoB | flowN1Deltas | 0 to 3 | 2,2,1 | 2,2,1 | PASS |
| algoB | flowN1Totals | 0 to 3 | 2,4,5 | 2,4,5 | PASS |
| algoB | flowN1Updates | 0 to 3 | 7 | 7 | PASS |
| algoB | flowN1Valid | validator | true | true | PASS |
| algoB | flowN1QuietMax | record off | 5 | 5 | PASS |
| algoB | flowN1QuietSize | record off | 0 | 0 | PASS |
| algoB | flowN1QuietValid | validator | true | true | PASS |
| algoB | flowZeroCapMax | zero edge | 5 | 5 | PASS |
| algoB | flowZeroCapValue | e5 | 0 | 0 | PASS |
| algoB | flowZeroCapValid | validator | true | true | PASS |
| algoB | flowAntiError | 0 to 2 | 0 | 0 | PASS |
| algoB | flowAntiMax | 0 to 2 | 3 | 3 | PASS |
| algoB | flowAntiValues | 0 to 2 | 3,0,3 | 3,0,3 | PASS |
| algoB | flowAntiReach0 | 0 to 2 | true | true | PASS |
| algoB | flowAntiReach1 | 0 to 2 | true | true | PASS |
| algoB | flowAntiReach2 | 0 to 2 | false | false | PASS |
| algoB | flowAntiCutCount | 0 to 2 | 1 | 1 | PASS |
| algoB | flowAntiCuts | 0 to 2 | 2 | 2 | PASS |
| algoB | flowAntiValid | validator | true | true | PASS |
| algoB | flowUnreachError | unreachable sink | 0 | 0 | PASS |
| algoB | flowUnreachMax | unreachable sink | 0 | 0 | PASS |
| algoB | flowUnreachCutCount | unreachable sink | 0 | 0 | PASS |
| algoB | flowUnreachReach1 | unreachable sink | true | true | PASS |
| algoB | flowUnreachReach2 | unreachable sink | false | false | PASS |
| algoB | flowUnreachValid | validator | true | true | PASS |
| algoB | flowSameSourceSink | 0 to 0 | 1 | 1 | PASS |
| algoB | flowBadSource | -1 | 1 | 1 | PASS |
| algoB | flowBadSink | 99 | 1 | 1 | PASS |
| algoB | flowUndirected | 0-1 | 1 | 1 | PASS |
| algoB | flowNegativeCapacity | capacity -1 | 1 | 1 | PASS |
| algoB | rejectMstHeavier | e1 to e0 | false | false | PASS |
| algoB | rejectMstDuplicate | duplicate edge | false | false | PASS |
| algoB | rejectMstTotal | total+1 | false | false | PASS |
| algoB | rejectMstConnected | connected false | false | false | PASS |
| algoB | rejectMstDropped | drop edge | false | false | PASS |
| algoB | rejectBridgeMissing | drop bridge | false | false | PASS |
| algoB | rejectBridgeArticulation | drop articulation | false | false | PASS |
| algoB | rejectBridgeDisc | disc start | false | false | PASS |
| algoB | rejectBridgeExtra | e0 not bridge | false | false | PASS |
| algoB | rejectFlowCapacity | flow 4/3 | false | false | PASS |
| algoB | rejectFlowConservation | drop e2 | false | false | PASS |
| algoB | rejectFlowMax | flow 6 | false | false | PASS |
| algoB | rejectFlowCut | missing e1 | false | false | PASS |
| algoB | rejectFlowReach | sink reachable | false | false | PASS |
| dijkstra | gError | source 0 | 0 | 0 | PASS |
| dijkstra | gDistFirst | v0..v3 | 0,3,1,4 | 0,3,1,4 | PASS |
| dijkstra | gDist4 | v4 isolated | 1000000000 | 1000000000 | PASS |
| dijkstra | gParent1 | v1 | 2 | 2 | PASS |
| dijkstra | gParent2 | v2 | 0 | 0 | PASS |
| dijkstra | gParent3 | v3 | 1 | 1 | PASS |
| dijkstra | gParentEdge1 | v1 | 2 | 2 | PASS |
| dijkstra | gParentEdge2 | v2 | 1 | 1 | PASS |
| dijkstra | gParentEdge3 | v3 | 3 | 3 | PASS |
| dijkstra | gSettleCount | reachable 4 | 4 | 4 | PASS |
| dijkstra | gSettleOrder | from 0 | 0,2,1,3 | 0,2,1,3 | PASS |
| dijkstra | gPathLen | to 3 | 4 | 4 | PASS |
| dijkstra | gPath | to 3 | 0,2,1,3 | 0,2,1,3 | PASS |
| dijkstra | gUnreachable | to 4 | 0 | 0 | PASS |
| dijkstra | gSettleSteps | trace | 4 | 4 | PASS |
| dijkstra | gValid | validator | true | true | PASS |
| dijkstra | quietDist | record off | 0,3,1,4 | 0,3,1,4 | PASS |
| dijkstra | quietSettleCount | record off | 4 | 4 | PASS |
| dijkstra | quietTraceSize | record off | 0 | 0 | PASS |
| dijkstra | quietValid | validator | true | true | PASS |
| dijkstra | zeroError | source 0 | 0 | 0 | PASS |
| dijkstra | zeroDist | 0,0,5 | 0,0,5 | 0,0,5 | PASS |
| dijkstra | zeroParent2 | tie keeps first | 0 | 0 | PASS |
| dijkstra | zeroValid | validator | true | true | PASS |
| dijkstra | negativeError | w -1 | 2 | 2 | PASS |
| dijkstra | negativeDist0 | initialised | 1000000000 | 1000000000 | PASS |
| dijkstra | negativeParent0 | initialised | -1 | -1 | PASS |
| dijkstra | negativeSettleCount | initialised | 0 | 0 | PASS |
| dijkstra | negativeFlag | initialised | false | false | PASS |
| dijkstra | negativeCycleVertex | initialised | -1 | -1 | PASS |
| dijkstra | negativeTraceSize | no INIT | 0 | 0 | PASS |
| dijkstra | negativeRejected | validator | false | false | PASS |
| dijkstra | badSourceNeg | -1 | 1 | 1 | PASS |
| dijkstra | badSourceNegRejected | validator | false | false | PASS |
| dijkstra | badSourceHigh | 9 | 1 | 1 | PASS |
| dijkstra | badSourceHighRejected | validator | false | false | PASS |
| dijkstra | singleDist | v0 | 0 | 0 | PASS |
| dijkstra | singleSettleCount | v0 | 1 | 1 | PASS |
| dijkstra | singleSettleOrder | v0 | 0 | 0 | PASS |
| dijkstra | singleValid | validator | true | true | PASS |
| dijkstra | starSettleOrder | ties by id | 0,1,2,3 | 0,1,2,3 | PASS |
| dijkstra | starValid | validator | true | true | PASS |
| dijkstra | rejectDist | validator | false | false | PASS |
| mission | loadLevel | test level | true | true | PASS |
| mission | init | test mission | true | true | PASS |
| mission | vertexCount | 3 | 3 | 3 | PASS |
| mission | edgeCount | 2 | 2 | 2 | PASS |
| mission | title | Base | Base | Base | PASS |
| mission | objective | Trace walk | Trace walk | Trace walk | PASS |
| mission | initialStatus | playing | 0 | 0 | PASS |
| mission | initialHeat | 0 | 0 | 0 | PASS |
| mission | initialCapacity | selection | 0 | 0 | PASS |
| mission | initialMistakes | 0 | 0 | 0 | PASS |
| mission | mistakeBudget | 2 | 2 | 2 | PASS |
| mission | initialStars | 0 | 0 | 0 | PASS |
| mission | initialReference | empty |  |  | PASS |
| mission | initialExplanation | empty |  |  | PASS |
| mission | initialMessage | empty |  |  | PASS |
| mission | initialSections | one | 1 | 1 | PASS |
| mission | panelTitle | STEP | STEP | STEP | PASS |
| mission | panelLine | step 0 of 5 | step 0 of 5 | step 0 of 5 | PASS |
| mission | initialV0 | normal | 0 | 0 | PASS |
| mission | initialE0 | normal | 0 | 0 | PASS |
| mission | initialVAllNormal | all vertices | true | true | PASS |
| mission | initialEAllNormal | all edges | true | true | PASS |
| mission | traceSize | 5 | 5 | 5 | PASS |
| mission | stageIndex | 0 | 0 | 0 | PASS |
| mission | stageCount | 1 | 1 | 1 | PASS |
| mission | afterOneV0 | frontier | 2 | 2 | PASS |
| mission | afterOneMessage | step text | step 0 | step 0 | PASS |
| mission | afterOnePanel | step 1 of 5 | step 1 of 5 | step 1 of 5 | PASS |
| mission | afterTwoV0 | visited | 3 | 3 | PASS |
| mission | afterTwoMessage | step text | step 1 | step 1 | PASS |
| mission | afterThreeV1 | frontier | 2 | 2 | PASS |
| mission | afterFourE0 | accepted | 4 | 4 | PASS |
| mission | finalStatus | success | 1 | 1 | PASS |
| mission | finalStars | 3 | 3 | 3 | PASS |
| mission | finalReference | last expected | done | done | PASS |
| mission | finalExplanation | default empty |  |  | PASS |
| mission | finalMessage | validator ok | ok | ok | PASS |
| mission | finalStepIndex | 5 | 5 | 5 | PASS |
| mission | afterEndStatus | unchanged | 1 | 1 | PASS |
| mission | afterEndStepIndex | unchanged | 5 | 5 | PASS |
| mission | afterEndStars | unchanged | 3 | 3 | PASS |
| mission | afterEndVStates | unchanged | true | true | PASS |
| mission | afterEndEStates | unchanged | true | true | PASS |
| mission | afterEndMessage | unchanged | ok | ok | PASS |
| mission | restartVStates | all normal | true | true | PASS |
| mission | restartEStates | all normal | true | true | PASS |
| mission | restartStatus | playing | 0 | 0 | PASS |
| mission | restartStars | 0 | 0 | 0 | PASS |
| mission | restartHeat | 0 | 0 | 0 | PASS |
| mission | restartMistakes | 0 | 0 | 0 | PASS |
| mission | restartMessage | empty |  |  | PASS |
| mission | restartStepIndex | 0 | 0 | 0 | PASS |
| mission | runVStates | same as stepped | true | true | PASS |
| mission | runEStates | same as stepped | true | true | PASS |
| mission | runStatus | success | 1 | 1 | PASS |
| mission | runStars | 3 | 3 | 3 | PASS |
| mission | failedStatus | budget reached | 2 | 2 | PASS |
| mission | failedStars | 0 | 0 | 0 | PASS |
| mission | failedMistakes | 2 | 2 | 2 | PASS |
| mission | failedStepIndex | 0 | 0 | 0 | PASS |
| mission | failedStepStatus | unchanged | 2 | 2 | PASS |
| mission | failedStepIndexAfter | unchanged | 0 | 0 | PASS |
| mission | invalidStatus | failed | 2 | 2 | PASS |
| mission | invalidStars | 0 | 0 | 0 | PASS |
| mission | invalidReference | last expected | done | done | PASS |
| mission | invalidMessage | validator no | no | no | PASS |
| mission11 | factoryCreate | 1.1 | true | true | PASS |
| mission11 | factoryMessage | 1.1 | ok | ok | PASS |
| mission11 | initialSections | four panels | 4 | 4 | PASS |
| mission11 | initialStatus | playing | 0 | 0 | PASS |
| mission11 | initialStars | none | 0 | 0 | PASS |
| mission11 | initialMistakes | none | 0 | 0 | PASS |
| mission11 | initialChoiceCount | six | 6 | 6 | PASS |
| mission11 | choice0 | numeric start | 1 | 1 | PASS |
| mission11 | choice2 | answer | 3 | 3 | PASS |
| mission11 | choice5 | numeric end | 6 | 6 | PASS |
| mission11 | choice2Enabled | answer | true | true | PASS |
| mission11 | choice5Enabled | numeric end | true | true | PASS |
| mission11 | questionLine0 | first question | Q 1 of 4 | Q 1 of 4 | PASS |
| mission11 | questionPrompt | degree C | How many streets touch district C | How many streets touch district C | PASS |
| mission11 | questionHighlight | prompt line | 1 | 1 | PASS |
| mission11 | initialV2 | frontier | 2 | 2 | PASS |
| mission11 | initialV0 | normal | 0 | 0 | PASS |
| mission11 | initialV4 | normal | 0 | 0 | PASS |
| mission11 | initialEdgesNormal | all edges | true | true | PASS |
| mission11 | objective | stage prompt | How many streets touch district C | How many streets touch district C | PASS |
| mission11 | initialMessage | empty |  |  | PASS |
| mission11 | initialReference | empty |  |  | PASS |
| mission11 | initialExplanation | empty |  |  | PASS |
| mission11 | initialHeat | selection | 0 | 0 | PASS |
| mission11 | initialCapacity | selection | 0 | 0 | PASS |
| mission11 | mistakeBudget | level file | 3 | 3 | PASS |
| mission11 | traceSize | four questions plus done | 5 | 5 | PASS |
| mission11 | adjTitle | panel 0 | ADJACENCY | ADJACENCY | PASS |
| mission11 | adjA | neighbours | A: B C | A: B C | PASS |
| mission11 | adjB | neighbours | B: A C | B: A C | PASS |
| mission11 | adjC | neighbours | C: A B D | C: A B D | PASS |
| mission11 | adjD | neighbours | D: C E | D: C E | PASS |
| mission11 | adjE | neighbours | E: D | E: D | PASS |
| mission11 | matrixTitle | panel 1 | MATRIX | MATRIX | PASS |
| mission11 | matrixHeader | labels |   A B C D E |   A B C D E | PASS |
| mission11 | matrixRowA | weights | A - 1 2 - - | A - 1 2 - - | PASS |
| mission11 | matrixRowC | weights | C 2 3 - 4 - | C 2 3 - 4 - | PASS |
| mission11 | edgesTitle | panel 2 | EDGES | EDGES | PASS |
| mission11 | edgeLine0 | first edge | e0: A-B w1 | e0: A-B w1 | PASS |
| mission11 | edgeLine4 | last edge | e4: D-E w5 | e4: D-E w5 | PASS |
| mission11 | questionTitle | panel 3 | QUESTION | QUESTION | PASS |
| mission11 | graphVertices | level 1.1 | 5 | 5 | PASS |
| mission11 | graphEdges | level 1.1 | 5 | 5 | PASS |
| mission11 | canvasBounds | x 40..820 y 120..640 | true | true | PASS |
| mission11 | relativeLayout | A left B top C middle D right E bottom-right | true | true | PASS |
| mission11 | weight0 | edge weight | 1 | 1 | PASS |
| mission11 | weight1 | edge weight | 2 | 2 | PASS |
| mission11 | weight2 | edge weight | 3 | 3 | PASS |
| mission11 | weight3 | edge weight | 4 | 4 | PASS |
| mission11 | weight4 | edge weight | 5 | 5 | PASS |
| mission11 | wrongQ1Mistakes | one | 1 | 1 | PASS |
| mission11 | wrongQ1Status | playing | 0 | 0 | PASS |
| mission11 | wrongQ1Question | unchanged | Q 1 of 4 | Q 1 of 4 | PASS |
| mission11 | wrongQ1Prompt | unchanged | How many streets touch district C | How many streets touch district C | PASS |
| mission11 | wrongQ1Message | retry | Wrong answer, try again | Wrong answer, try again | PASS |
| mission11 | ignoredVertexMistakes | unchanged | 1 | 1 | PASS |
| mission11 | ignoredVertexQuestion | unchanged | Q 1 of 4 | Q 1 of 4 | PASS |
| mission11 | ignoredVertexFrontier | still C | 2 | 2 | PASS |
| mission11 | restartVertices | initial states | true | true | PASS |
| mission11 | restartEdges | initial states | true | true | PASS |
| mission11 | restartStatus | playing | 0 | 0 | PASS |
| mission11 | restartStars | none | 0 | 0 | PASS |
| mission11 | restartMistakes | none | 0 | 0 | PASS |
| mission11 | restartMessage | empty |  |  | PASS |
| mission11 | restartChoiceCount | six | 6 | 6 | PASS |
| mission11 | restartQuestionLine | first | Q 1 of 4 | Q 1 of 4 | PASS |
| mission11 | restartPrompt | first | How many streets touch district C | How many streets touch district C | PASS |
| mission11 | q2Line | second question | Q 2 of 4 | Q 2 of 4 | PASS |
| mission11 | q2Prompt | next to A | Click a district next to A | Click a district next to A | PASS |
| mission11 | q2OldFrontier | normal | 0 | 0 | PASS |
| mission11 | q2ChoicesDisabled | choice ignored | false | false | PASS |
| mission11 | q2ChoiceCount | six disabled slots | 6 | 6 | PASS |
| mission11 | q2ChoiceMistakes | unchanged | 0 | 0 | PASS |
| mission11 | q2ChoicePrompt | unchanged | Click a district next to A | Click a district next to A | PASS |
| mission11 | q3Line | third question | Q 3 of 4 | Q 3 of 4 | PASS |
| mission11 | q3Prompt | first absent pair | Is there a street between A and D | Is there a street between A and D | PASS |
| mission11 | q3VisitedNeighbour | B | 3 | 3 | PASS |
| mission11 | q3FrontierA | A | 2 | 2 | PASS |
| mission11 | q3FrontierD | D | 2 | 2 | PASS |
| mission11 | q3YesText | button 0 | YES | YES | PASS |
| mission11 | q3YesEnabled | button 0 | true | true | PASS |
| mission11 | q3NoText | button 1 | NO | NO | PASS |
| mission11 | q3OtherDisabled | button 2 | false | false | PASS |
| mission11 | q4Line | fourth question | Q 4 of 4 | Q 4 of 4 | PASS |
| mission11 | q4Prompt | edge list | How many streets are in the edge list | How many streets are in the edge list | PASS |
| mission11 | q4FrontierA | cleared | 0 | 0 | PASS |
| mission11 | q4FrontierD | cleared | 0 | 0 | PASS |
| mission11 | q4VisitedNeighbour | kept | 3 | 3 | PASS |
| mission11 | q4Choice0 | numeric start | 3 | 3 | PASS |
| mission11 | q4Choice2 | answer | 5 | 5 | PASS |
| mission11 | q4Choice5 | numeric end | 8 | 8 | PASS |
| mission11 | handStatus | success | 1 | 1 | PASS |
| mission11 | handStars | no mistakes | 3 | 3 | PASS |
| mission11 | handReference | expected text | 3 | 3 | PASS |
| mission11 | handMistakes | none | 0 | 0 | PASS |
| mission11 | handMessage | correct | Correct | Correct | PASS |
| mission11 | handExplanation | degree summary | Degree counts the streets at a district. The adjacency list, the matrix and the edge list describe the same graph. | Degree counts the streets at a district. The adjacency list, the matrix and the edge list describe the same graph. | PASS |
| mission11 | handChoiceCount | six | 6 | 6 | PASS |
| mission11 | handEdgesNormal | untouched | true | true | PASS |
| mission11 | oneWrongStatus | success | 1 | 1 | PASS |
| mission11 | oneWrongStars | two | 2 | 2 | PASS |
| mission11 | oneWrongMistakes | one | 1 | 1 | PASS |
| mission11 | twoWrongStatus | success | 1 | 1 | PASS |
| mission11 | twoWrongStars | one | 1 | 1 | PASS |
| mission11 | twoWrongMistakes | two | 2 | 2 | PASS |
| mission11 | lateWrongMistakes | one | 1 | 1 | PASS |
| mission11 | lateWrongStatus | playing | 0 | 0 | PASS |
| mission11 | lateWrongLine | still fourth | Q 4 of 4 | Q 4 of 4 | PASS |
| mission11 | lateWrongMessage | retry | Wrong answer, try again | Wrong answer, try again | PASS |
| mission11 | lateWrongRecovered | success | 1 | 1 | PASS |
| mission11 | lateWrongRecoveredStars | two | 2 | 2 | PASS |
| mission11 | failedStatus | budget reached | 2 | 2 | PASS |
| mission11 | failedStars | none | 0 | 0 | PASS |
| mission11 | failedMistakes | three | 3 | 3 | PASS |
| mission11 | failedLine | still first | Q 1 of 4 | Q 1 of 4 | PASS |
| mission11 | failedAfterStatus | unchanged | 2 | 2 | PASS |
| mission11 | failedAfterStars | unchanged | 0 | 0 | PASS |
| mission11 | failedAfterMistakes | unchanged | 3 | 3 | PASS |
| mission11 | failedAfterStates | unchanged | true | true | PASS |
| mission11 | q2SelfMistakes | one | 1 | 1 | PASS |
| mission11 | q2SelfStatus | playing | 0 | 0 | PASS |
| mission11 | q2SelfLine | unchanged | Q 2 of 4 | Q 2 of 4 | PASS |
| mission11 | q2SelfRejected | A | 5 | 5 | PASS |
| mission11 | q2OtherMistakes | two | 2 | 2 | PASS |
| mission11 | q2OtherOldRejected | cleared | 0 | 0 | PASS |
| mission11 | q2OtherRejected | D | 5 | 5 | PASS |
| mission11 | q2OtherLine | unchanged | Q 2 of 4 | Q 2 of 4 | PASS |
| mission11 | q2RecoveredLine | third | Q 3 of 4 | Q 3 of 4 | PASS |
| mission11 | q2RecoveredVisited | B | 3 | 3 | PASS |
| mission11 | q2RecoveredFrontier | D | 2 | 2 | PASS |
| mission11 | q2WrongFinalStatus | success | 1 | 1 | PASS |
| mission11 | q2WrongFinalStars | one | 1 | 1 | PASS |
| mission11 | q2WrongFinalMistakes | two | 2 | 2 | PASS |
| mission11 | q3WrongMistakes | one | 1 | 1 | PASS |
| mission11 | q3WrongStatus | playing | 0 | 0 | PASS |
| mission11 | q3WrongLine | still third | Q 3 of 4 | Q 3 of 4 | PASS |
| mission11 | q3WrongMessage | retry | Wrong answer, try again | Wrong answer, try again | PASS |
| mission11 | q3WrongFinalStatus | success | 1 | 1 | PASS |
| mission11 | q3WrongFinalStars | two | 2 | 2 | PASS |
| mission11 | runStatus | success | 1 | 1 | PASS |
| mission11 | runStars | three | 3 | 3 | PASS |
| mission11 | runReference | expected text | 3 | 3 | PASS |
| mission11 | runMistakes | none | 0 | 0 | PASS |
| mission11 | runMatchesHandVertices | same states | true | true | PASS |
| mission11 | runMatchesHandEdges | same states | true | true | PASS |
| mission11 | afterFourStatus | playing | 0 | 0 | PASS |
| mission11 | afterFourStepIndex | four | 4 | 4 | PASS |
| mission11 | afterFourLine | fourth | Q 4 of 4 | Q 4 of 4 | PASS |
| mission11 | afterFourVisited | B | 3 | 3 | PASS |
| mission11 | steppedStatus | success | 1 | 1 | PASS |
| mission11 | steppedStars | three | 3 | 3 | PASS |
| mission11 | steppedStepIndex | done | 5 | 5 | PASS |
| mission11 | steppedMatchesHand | same vertices | true | true | PASS |
| mission11 | steppedMatchesHandEdges | same edges | true | true | PASS |
| mission11 | runMatchesStepped | same vertices | true | true | PASS |
| mission11 | afterEndStatus | unchanged | 1 | 1 | PASS |
| mission11 | afterEndStars | unchanged | 3 | 3 | PASS |
| mission11 | afterEndStepIndex | unchanged | 5 | 5 | PASS |
| mission11 | afterEndStates | unchanged | true | true | PASS |
| mission11 | mismatchLoad | level text | true | true | PASS |
| mission11 | mismatchInit | rejected | false | false | PASS |
| mission11 | mismatchMessagePart | reference mismatch | true | true | PASS |
| mission11 | mismatchMessage | model and file | reference mismatch: model degree 3, level file 99 | reference mismatch: model degree 3, level file 99 | PASS |
| mission11 | missingMission | 9.9 | true | true | PASS |
| mission11 | missingMessage | not found or cannot open | true | true | PASS |
| mission11 | notImplementedMission | 2.1 | true | true | PASS |
| mission11 | notImplementedMessage | not implemented or not found | true | true | PASS |
| mission11 | ringInit | six vertex ring | true | true | PASS |
| mission11 | ringQ1Prompt | lowest id tie | How many streets touch district A | How many streets touch district A | PASS |
| mission11 | ringQ1Frontier | A | 2 | 2 | PASS |
| mission11 | ringQ1Choice0 | zero start | 0 | 0 | PASS |
| mission11 | ringQ1Choice2 | degree two | 2 | 2 | PASS |
| mission11 | ringQ2Line | second | Q 2 of 4 | Q 2 of 4 | PASS |
| mission11 | ringQ3Prompt | first absent pair | Is there a street between A and C | Is there a street between A and C | PASS |
| mission11 | ringQ3FrontierA | A | 2 | 2 | PASS |
| mission11 | ringQ3FrontierC | C | 2 | 2 | PASS |
| mission11 | ringQ3VisitedB | B | 3 | 3 | PASS |
| mission11 | ringQ3No | answer | NO | NO | PASS |
| mission11 | ringQ4Line | fourth | Q 4 of 4 | Q 4 of 4 | PASS |
| mission11 | ringQ4Choice0 | six minus two | 4 | 4 | PASS |
| mission11 | ringQ4Choice2 | edge count | 6 | 6 | PASS |
| mission11 | ringQ4Choice5 | numeric end | 9 | 9 | PASS |
| mission11 | ringFinalStatus | success | 1 | 1 | PASS |
| mission11 | ringFinalStars | three | 3 | 3 | PASS |
| mission11 | ringFinalMistakes | none | 0 | 0 | PASS |
| missionB | factory31 | 3.1 | true | true | PASS |
| missionB | factory31Msg | 3.1 | ok | ok | PASS |
| missionB | run31Status | success | 1 | 1 | PASS |
| missionB | run31Stars | three | 3 | 3 | PASS |
| missionB | factory32 | 3.2 | true | true | PASS |
| missionB | run32Status | success | 1 | 1 | PASS |
| missionB | run32Stars | three | 3 | 3 | PASS |
| missionB | factory51 | 5.1 | true | true | PASS |
| missionB | run51Status | success | 1 | 1 | PASS |
| missionB | run51Stars | three | 3 | 3 | PASS |
| missionB | factory52 | 5.2 | true | true | PASS |
| missionB | run52Status | success | 1 | 1 | PASS |
| missionB | run52Stars | three | 3 | 3 | PASS |
| animation | defaultSpeed | 2 | true | true | PASS |
| animation | defaultPaused | false | false | false | PASS |
| animation | pausedSteps | none | 0 | 0 | PASS |
| animation | playingAfterPlay | true | true | true | PASS |
| animation | twoSteps | two | 2 | 2 | PASS |
| animation | carryFirst | none | 0 | 0 | PASS |
| animation | carrySecond | one | 1 | 1 | PASS |
| animation | speedEight | 8 | true | true | PASS |
| animation | eightSteps | eight | 8 | 8 | PASS |
| animation | finishSteps | three | 3 | 3 | PASS |
| animation | finishPaused | false | false | false | PASS |
| animation | stepOncePaused | one | 1 | 1 | PASS |
| animation | stepOnceStillPaused | false | false | false | PASS |
| animation | stepOnceAfterFinish | one | 1 | 1 | PASS |
| animation | stepOnceAfterFinishStatus | success | true | true | PASS |
| animation | restartCount | one | 1 | 1 | PASS |
| animation | restartPaused | false | false | false | PASS |
| animation | restartSteps | none | 0 | 0 | PASS |
| animation | restartStatus | playing | true | true | PASS |
| animation | fasterFour | 4 | true | true | PASS |
| animation | fasterEight | 8 | true | true | PASS |
| animation | fasterClamped | 8 | true | true | PASS |
| animation | slowerFour | 4 | true | true | PASS |
| animation | slowerTwo | 2 | true | true | PASS |
| animation | slowerOne | 1 | true | true | PASS |
| animation | slowerHalf | 0.5 | true | true | PASS |
| animation | slowerClamped | 0.5 | true | true | PASS |
| animation | toggleOn | true | true | true | PASS |
| animation | toggleOff | false | false | false | PASS |
| animation | nullSafe | false | false | false | PASS |
| animation | nullSpeed | 2 | true | true | PASS |
| animation | equivalenceSteps | five | 5 | 5 | PASS |
| animation | equivalencePlayedSteps | five | 5 | 5 | PASS |
| animation | equivalenceStatus | success | true | true | PASS |
| animation | equivalencePlaying | false | false | false | PASS |

Total: 874, Passed: 874, Failed: 0
