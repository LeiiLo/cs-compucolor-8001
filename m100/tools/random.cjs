'use strict';
// Plays with random keys, in rooms and with flags that change at random, and says what is wrong:
// memory that is not the game's, the stack, his place, the view, the LCD, what an event left, and
// what is missing in the corridor.
//   [CHAPTER=2 to 29] node tools/random.cjs [SEED] [SECONDS]
const fs = require('node:fs'), path = require('node:path');
const {story} = require('../tests/scene.cjs');
const {CHAPTER, names, stages} = require('../tests/story.cjs');
const {LEFT, RIGHT, UP, DOWN, TAPES} = require('./m100.cjs');

// The whole of the grassland in its seven parts, by its own columns.
const FIRST = [0, 24, 56, 104, 152, 192, 224], AFTER = [46, 78, 126, 174, 214, 246, 280], part = i => 'Weed' + (i ? i + 1 : '');
const GRASS = [[4, 18], [10, 12], [19, 12], [30, 13], [44, 10], [54, 13], [66, 12], [75, 13], [60, 12], [82, 16], [86, 14], [93, 13], [84, 17], [112, 17], [119, 17],
    [124, 14], [133, 12], [130, 14], [136, 9], [150, 13], [170, 15], [180, 14], [176, 15], [199, 15], [207, 13], [219, 16], [180, 6], [230, 14], [250, 15], [262, 14],
    [270, 16], [273, 6]];
const lessTop = top => ([x, y]) => [x, y - top];
const SPOTS = [{
    Start: [[10, 8]], Cave: [[37, 11]], Pole: [[8, 9]], Mimi: [[8, 6]], Pool: [[36, 14]], Cemet: [[2, 12]], Plant: [[2, 11]], Comu: [[7, 10]],
    MiBox: [[10, 9]], Barr: [[5, 9]], Pens1: [[17, 8]],
}, {
    Eggs: [[5, 6], [40, 6], [70, 6], [96, 6], [108, 5]], Eggs2: [[13, 2], [25, 11], [50, 6], [79, 6], [96, 6]],
    Eggs3: [[20, 6], [32, 7], [60, 6], [71, 10], [90, 7], [103, 8], [109, 8]], Pens1: [[17, 8]], EggX: [[4, 10]], Egg6: [[9, 8]],
    EggR: [[10, 8], [18, 4]], EgEnd1: [[10, 9]], Cthu: [[11, 12], [12, 2]], Egg1: [[9, 8]],
}, {
    Weed: [[4, 18], [10, 12], [19, 12], [30, 13], [44, 10]], Weed2: [[6, 13], [22, 10], [30, 13], [42, 12], [51, 13]],
    Weed3: [[4, 12], [19, 13], [26, 16], [30, 14], [37, 13]], Weed4: [[4, 17], [32, 17], [39, 17], [44, 14], ...(CHAPTER > 3 ? [[53, 12]] : [])],      // 3A ends before that one
    Santa: [[16, 8]], Chako: [[10, 7]], Pens1: [[17, 8]], Mimi: [[8, 6], [24, 28]], MiBox: [[10, 9]], Comu: [[7, 10]],
}, {
    Weed: [[10, 14], [16, 9], [30, 13], [50, 15], [60, 14]], Weed2: [[8, 15], [31, 15], [39, 13], [51, 16], [12, 6]],
    Weed3: [[11, 16], [22, 14], [42, 15], [54, 14], [62, 16], [65, 6]],
    Malco: [[16, 7]], WeedS: [[10, 7]], WeedD: [[10, 9]], Frog: [[6, 13]], WeedB: [[7, 9]],
}, {
    ...Object.fromEntries(FIRST.map((first, i) => [part(i), GRASS.filter(([x]) => x > first + 3 && x < AFTER[i] - 3).map(([x, y]) => [x - first, y])])),
    Santa: [[16, 8]], Chako: [[10, 7]], Malco: [[16, 7]], WeedS: [[10, 7]], Shelt: [[6, 10], [15, 10]],
}, {
    Sand: [[8, 15], [4, 18], [12, 27], [10, 24], [25, 32], [32, 32], [20, 11], [50, 9]], Sand2: [[24, 4], [38, 12], [47, 14], [56, 12], [65, 14]],
    Sand3: [[8, 14], [18, 12], [27, 5], [45, 10], [48, 8], [64, 14], [80, 14]], Sand4: [[10, 13], [20, 12], [27, 13], [47, 7], [60, 12], [72, 12]],
    Pens1: [[8, 8], [17, 8]], Curly: [[6, 9], [16, 8]], CurlyS: [[7, 9]],
}, {
    Sand: [[4, 12], [12, 12], [21, 12], [27, 9], [33, 26], [37, 26], [39, 4]],
    Sand2: [[10, 41], [11, 9], [11, 15], [11, 21], [11, 27], [13, 12], [14, 35], [18, 46], [20, 27], [23, 13], [24, 16], [27, 47]],
    Sand3: [[10, 47], [14, 27], [19, 47], [23, 27], [29, 39], [33, 21], [33, 34], [35, 42], [37, 47], [42, 24]],
    Sand4: [[13, 43], [19, 47], [22, 39], [25, 47], [29, 46], [32, 39], [39, 33], [39, 40], [41, 35], [50, 29], [50, 43]],
    Sand5: [[10, 30], [12, 40], [16, 47], [20, 39], [25, 47], [29, 39], [34, 47], [38, 39]],
    Sand6: [[22, 47], [23, 39], [31, 47], [39, 44], [46, 29], [49, 32], [49, 38], [58, 32], [67, 36]],
    Curly: [[6, 9], [16, 8]], CurlyS: [[7, 9]], Jenka1: [[5, 10], [14, 7]], Dark: [[5, 12], [9, 5], [14, 10], [17, 4]],
}, {
    Sand: [[5, 26], [31, 16], [20, 24], [8, 26], [20, 35], [36, 41], [41, 43], [28, 47], [34, 47], [40, 47]], Sand2: [[38, 21], [24, 27], [32, 39], [13, 43], [16, 44], [11, 47], [22, 47], [34, 47], [45, 47]],
    Sand3: [[52, 29], [45, 35], [52, 35], [24, 39], [44, 41], [20, 43], [7, 47], [14, 47], [22, 47]], Sand4: [[10, 30], [8, 35], [23, 39], [40, 39], [8, 42], [18, 47], [25, 47], [37, 47], [45, 47]],
    Sand5: [[51, 32], [57, 36], [63, 36], [6, 39], [17, 39], [40, 41], [9, 47], [15, 47], [22, 47]],
    Gard: [[5, 9], [6, 9], [21, 9], [23, 9], [10, 10], [13, 10], [15, 10]], Jenka2: [[14, 7], [6, 10], [12, 10]],                      // outside the storehouse he is never free to walk
}, {
    MazeI: [[17, 64], [12, 64], [6, 58], [14, 53], [8, 46], [18, 41], [10, 38], [5, 31], [19, 27], [3, 20], [12, 12], [6, 8], [17, 4]],
    MazeH: [[35, 13], [5, 3], [14, 5], [22, 13], [5, 10]], MazeO: [[12, 2], [6, 7], [14, 9]], MazeD: [[12, 9], [6, 9]], MazeA: [[6, 9], [20, 9], [15, 5]],
    MazeW: [[6, 15], [15, 14], [26, 9], [34, 8], [44, 8], [50, 11], [58, 12], [70, 8], [76, 15], [84, 15], [88, 15], [95, 3], [96, 15], [100, 5], [102, 13], [104, 15]],
}, {
    MazeW: [[7, 14], [20, 13], [40, 12], [50, 14], [60, 11], [70, 14], [92, 13]], MazeB: [[4, 13], [16, 13], [10, 27], [17, 6], [9, 20], [14, 33], [5, 33]],
    MazeS: [[3, 12], [6, 13], [10, 12], [14, 12], [17, 11]],
}, {
    MazeM: [[12, 10], [33, 10], [15, 30], [5, 31], [9, 33], [8, 40], [12, 53], [3, 52], [31, 30], [33, 53], [26, 45]],
    MazeM2: [[16, 10], [36, 10], [21, 30], [36, 30], [21, 53], [36, 53]],
    MazeM3: [[16, 6], [22, 10], [37, 10], [16, 31], [27, 31], [35, 31], [28, 53], [22, 50]],
    MazeM4: [[12, 8], [27, 8], [36, 10], [50, 15], [49, 23], [42, 18], [36, 28], [19, 30]],
    MazeA: [[6, 9], [20, 9], [15, 5], [26, 5]],
}, {
    Almond: [[6, 17], [9, 21], [15, 16], [24, 16], [28, 16], [30, 24], [34, 24], [36, 20], [36, 16], [43, 16], [47, 14], [55, 13], [63, 17], [70, 16], [72, 24]],
    Drain: [[4, 5], [8, 9], [4, 9], [16, 9], [12, 9]],
}, {
    River: [[30, 18], [28, 20], [48, 14], [66, 5], [35, 24], [28, 30], [28, 36], [50, 28], [66, 34], [60, 37], [20, 40], [50, 41], [56, 22]],
    River2: [[22, 3], [16, 5], [46, 7], [26, 18], [34, 14], [38, 22], [16, 37], [46, 38], [46, 26]],
    River3: [[14, 7], [23, 20], [34, 20], [37, 24], [16, 30], [28, 31], [26, 36], [16, 38], [29, 24], [24, 26]],
    River4: [[45, 8], [25, 6], [32, 7], [17, 7], [15, 21], [25, 21], [20, 18], [15, 27], [30, 28], [28, 39], [10, 38], [43, 16]],
    Pixel: [[6, 9], [15, 9], [10, 9]], Stream: [[18, 8], [10, 4], [27, 12], [24, 2], [14, 13]],
}, {
    Pens1: [[14, 8], [5, 8], [17, 8]], MiBox: [[10, 9]], Pole: [[9, 9], [13, 9]], Pool: [[16, 12], [34, 11], [35, 14], [11, 12], [6, 12]],
    Mimi: [[7, 53], [17, 53], [18, 37], [28, 44], [10, 34], [21, 34], [40, 34], [44, 21], [10, 6], [2, 38], [16, 45]], Cemet: [[20, 7], [14, 8], [11, 15], [16, 8], [8, 5], [22, 14]],
    Cave: [[37, 11], [32, 13], [45, 11], [16, 19], [12, 22], [18, 22], [9, 27], [16, 32], [32, 36], [37, 38], [54, 36]],
}, {
    Eggs2: [[7, 6], [16, 7], [22, 10], [34, 11], [52, 12], [58, 11], [64, 10]], Eggs22: [[20, 12], [28, 6], [30, 12], [36, 7], [42, 3], [48, 12], [57, 4], [62, 6], [70, 12]],
    Eggs23: [[8, 6], [14, 12], [16, 2], [22, 6], [32, 12], [44, 11], [50, 13], [55, 3], [62, 12]], Eggs24: [[6, 12], [16, 14], [35, 14], [36, 4], [42, 6], [50, 4], [60, 6], [66, 7]],
    Eggs25: [[7, 6], [18, 8], [30, 11], [36, 10], [42, 7], [48, 12], [54, 7], [66, 8], [70, 8], [70, 8], [76, 8]],
    Cthu2: [[11, 12], [12, 2]], EggR2: [[4, 4], [10, 12], [18, 8], [7, 12], [14, 12]], EgEnd2: [[10, 9]],
}, {
    EggX2: [[4, 10], [12, 10], [16, 10]], Itoh: [[4, 9], [9, 9], [12, 9], [17, 8]], Little: [[14, 9], [10, 9], [5, 9]], Clock: [[14, 7], [8, 9], [4, 9]],
    Oside: [[75, 5], [66, 7], [57, 9], [56, 19], [54, 22], [56, 31]], Oside2: [[54, 12], [56, 15], [56, 30], [56, 21], [49, 38], [45, 41]],
    Oside3: [[45, 7], [40, 11], [40, 14], [37, 19], [30, 21], [27, 25], [22, 35], [24, 43]], Oside4: [[22, 5], [21, 10], [24, 13], [30, 20], [40, 24], [24, 26], [23, 29]],
    Oside5: [[27, 9], [27, 12], [18, 17], [9, 15], [27, 19], [25, 22], [24, 31]], Oside6: [[24, 9], [22, 12], [19, 21], [21, 25], [24, 29], [24, 35], [10, 38], [3, 41], [5, 33]],
}, {
    Cent: [[12, 36], [18, 33], [24, 41], [30, 57], [40, 57], [50, 57], [27, 50], [46, 40]].map(lessTop(28)), Cent2: [[60, 57], [68, 57], [80, 57], [90, 57], [99, 44], [102, 55], [70, 34], [94, 36]].map(lessTop(28)),
    Cent3: [[8, 66], [6, 67], [21, 74], [36, 78], [50, 78], [59, 78], [66, 76], [27, 81]].map(lessTop(52)), Cent4: [[118, 83], [110, 83], [89, 77], [89, 83], [72, 84], [100, 72], [80, 66]].map(lessTop(52)),
    Cent5: [[90, 86], [100, 88], [104, 90], [88, 92], [80, 95]].map(lessTop(74)), Cent6: [[20, 104], [1, 103], [10, 107], [38, 104], [50, 107], [28, 97], [63, 100], [70, 96]].map(lessTop(84)),
    Jail1: [[11, 14], [14, 14], [5, 14], [3, 2], [24, 13], [18, 14]], CentW: [[9, 9], [14, 9], [18, 9]],
}, {
    Cent: [[8, 66], [6, 67], [15, 69], [21, 74], [36, 78], [50, 78], [56, 78], [27, 81]].map(lessTop(58)), Cent2: [[62, 78], [66, 76], [80, 66], [89, 77], [89, 83], [72, 84], [100, 72], [110, 83], [118, 83]].map(lessTop(58)),
    Momo: [[9, 4], [8, 8], [9, 8], [15, 7], [15, 12], [12, 12], [10, 12]], lounge: [[26, 8], [5, 6], [13, 6], [20, 6], [18, 12]], Itoh: [[4, 9], [11, 9], [9, 9], [17, 8]],
}, {
    Cent: [[66, 76], [72, 78], [72, 84], [74, 78], [80, 66], [89, 77], [84, 83]].map(lessTop(58)), Cent2: [[118, 83], [110, 83], [89, 83], [100, 88], [104, 90], [88, 92], [89, 77]].map(lessTop(74)),
    Cent3: [[20, 104], [1, 103], [10, 107], [38, 104], [50, 107], [28, 97], [63, 100], [70, 96], [108, 104], [100, 104]].map(lessTop(84)),
    Momo: [[9, 4], [8, 8], [15, 7], [15, 12], [12, 12]], Itoh: [[4, 9], [11, 9], [9, 9], [17, 8]], CentW: [[9, 9], [14, 9], [18, 9]], Mapi: [[8, 10], [12, 10], [14, 10], [5, 10]],
}, {
    // The rocket, the ledge below, the Puppy, among the presses, and the door at the top. Then the cave.
    Cent: [[72, 77], [74, 76], [68, 58], [70, 44], [74, 30], [80, 9], [76, 9]].map(lessTop(6)), Priso1: [[14, 8], [30, 8], [44, 8], [9, 4]], Priso12: [[58, 8], [62, 11], [65, 15], [59, 19], [55, 23]],
    Priso13: [[20, 32], [26, 28], [35, 26], [45, 23], [15, 39], [37, 40], [43, 40]].map(lessTop(10)), Priso14: [[54, 39], [67, 39], [75, 37], [92, 40], [90, 39], [66, 32], [80, 29]].map(lessTop(14)),
    Priso15: [[14, 54], [27, 54], [33, 53], [43, 54], [8, 52]].map(lessTop(38)), Priso16: [[64, 54], [75, 52], [91, 47], [96, 50], [54, 54]].map(lessTop(38)),
}, {
    Priso2: [[9, 8], [14, 8], [30, 8], [39, 8], [47, 11]], Priso22: [[55, 8], [68, 8], [72, 11], [77, 11], [83, 8], [92, 8], [94, 21], [79, 19], [64, 19]],
    Priso23: [[30, 40], [16, 40], [12, 36], [24, 30], [35, 23], [46, 18], [44, 40]].map(lessTop(10)), Priso24: [[54, 39], [61, 39], [70, 39], [71, 34], [78, 31], [67, 28], [53, 28]].map(lessTop(12)),
    Priso25: [[81, 39], [91, 40], [82, 30], [91, 44]].map(lessTop(12)), Priso26: [[7, 52], [14, 54], [23, 54], [30, 54], [43, 54]].map(lessTop(28)),
    Priso27: [[52, 54], [61, 54], [67, 54], [78, 54], [73, 53], [93, 54], [95, 48]].map(lessTop(38)),
}, {
    // The ground, the sky above it, and the tower. Then the two rooms.
    Blcny1: [[7, 74], [18, 74], [16, 69], [30, 73], [40, 72], [50, 71]].map(lessTop(54)), Blcny12: [[70, 72], [79, 73], [90, 71], [94, 68], [102, 68], [112, 64], [116, 62]].map(lessTop(52)),
    Blcny13: [[4, 50], [20, 50], [38, 44]].map(lessTop(28)), Blcny14: [[60, 50], [72, 40]].map(lessTop(28)), Blcny15: [[116, 57], [100, 50]].map(lessTop(28)),
    Blcny16: [[4, 12], [20, 10], [36, 34]], Blcny17: [[60, 20], [76, 6]], Blcny18: [[111, 14], [111, 21], [106, 30], [118, 24], [109, 14]],
    Ring1: [[12, 11], [22, 9], [25, 9], [33, 9], [6, 11]], Prefa1: [[10, 8], [12, 8]],
}, {
    // The floor, both its ends, and up at the opening.
    Ring2: [[4, 12], [1, 11], [10, 12], [20, 10], [24, 10], [30, 10], [36, 10], [3, 2], [28, 5]],
}, {
    // Before the first line, between the two, and all over the place of the fight.
    Ring3: [[3, 13], [10, 13], [14, 13], [19, 12], [22, 12], [26, 12], [30, 12], [35, 12], [38, 12]],
}, {
    // The falling Balcony from its tower to its edge, and the rooms before it and the Prefab Building.
    Blcny2: [[7, 74], [18, 74], [16, 69], [30, 73], [40, 72], [50, 71]].map(lessTop(54)), Blcny22: [[70, 72], [79, 73], [90, 71], [94, 68], [102, 68], [112, 64], [116, 62]].map(lessTop(52)),
    Blcny23: [[4, 50], [20, 50], [38, 44]].map(lessTop(28)), Blcny24: [[60, 50], [72, 40]].map(lessTop(28)), Blcny25: [[116, 57], [100, 50]].map(lessTop(28)),
    Ring1: [[12, 11], [22, 9], [4, 11]], Ring2: [[4, 12], [20, 10], [30, 10]], Ring3: [[4, 13], [14, 13], [30, 12]], Prefa2: [[10, 8], [12, 8], [8, 11]],
}, {
    Hell1: [[17, 6], [10, 10], [4, 20], [16, 21], [18, 26], [15, 32], [10, 38], [3, 60], [6, 97], [14, 97]],
    Hell2: [[4, 13], [20, 14], [40, 14], [60, 14], [80, 14]], Hell22: [[36, 14], [50, 14], [26, 11], [72, 14], [76, 11], [84, 14]],
}, {
    Hell3: [[66, 14], [56, 13], [46, 14], [36, 13], [24, 13], [10, 13]], Hell32: [[60, 13], [46, 12], [28, 12], [18, 12]], Hell33: [[64, 13], [52, 13], [40, 11], [28, 12], [16, 12]],
}, {
    Hell42: [[10, 29], [19, 21], [6, 29]], Statue: [[4, 10], [10, 11], [16, 10]], Ostep: [[5, 14], [18, 14], [30, 14]], Ballo1: [[10, 17], [20, 17], [30, 17]],
}, {
    Ballo1: [[20, 19], [6, 19], [33, 19]],
}][CHAPTER - 1];
const SEAMS = [[], [['Eggs', 106, 6], ['Eggs2', 18, 6], ['Eggs2', 94, 6], ['Eggs3', 18, 6]],
    [['Weed', 33, 12], ['Weed2', 10, 12], ['Weed2', 40, 12], ['Weed3', 9, 12], ['Weed3', 33, 14], ['Weed4', 10, 15]],
    [['Weed', 58, 14], ['Weed2', 10, 15], ['Weed2', 50, 16], ['Weed3', 10, 16]],
    [[35, 10], [67, 11], [115, 16], [163, 7], [203, 13], [235, 16]].flatMap(([x, y], i) => [[part(i), x - 2 - FIRST[i], y], [part(i + 1), x + 2 - FIRST[i + 1], y]]),
    [['Sand', 41, 8], ['Sand2', 13, 8], ['Sand2', 58, 14], ['Sand3', 14, 14], ['Sand3', 82, 14], ['Sand4', 14, 14]],
    [['Sand', 43, 9], ['Sand', 43, 25], ['Sand2', 9, 9], ['Sand2', 9, 25], ['Sand2', 29, 47], ['Sand2', 29, 18], ['Sand3', 9, 47], ['Sand3', 9, 18], ['Sand3', 43, 47], ['Sand4', 10, 47],
        ['Sand4', 53, 29], ['Sand4', 53, 40], ['Sand5', 9, 30], ['Sand5', 9, 40], ['Sand5', 43, 47], ['Sand5', 43, 38], ['Sand6', 21, 47], ['Sand6', 21, 38]],
    [['Sand', 34, 47], ['Sand2', 12, 47], ['Sand2', 42, 47], ['Sand3', 12, 47], ['Sand3', 52, 29], ['Sand4', 12, 29], ['Sand4', 42, 38], ['Sand5', 24, 38]], [], [],
    [['MazeM', 33, 10], ['MazeM', 33, 53], ['MazeM2', 13, 10], ['MazeM2', 35, 30], ['MazeM2', 35, 53], ['MazeM3', 13, 10], ['MazeM3', 13, 53], ['MazeM3', 35, 31], ['MazeM4', 13, 30]], [],
    [['River', 60, 18], ['River', 60, 39], ['River2', 12, 28], ['River2', 40, 7], ['River2', 40, 26], ['River2', 40, 38], ['River3', 12, 30], ['River3', 34, 7], ['River3', 34, 39], ['River4', 12, 30], ['River4', 12, 7]], [],
    [['Eggs2', 66, 12], ['Eggs22', 14, 12], ['Eggs22', 64, 12], ['Eggs22', 64, 6], ['Eggs23', 15, 2], ['Eggs23', 15, 12], ['Eggs23', 65, 2], ['Eggs23', 65, 12], ['Eggs24', 14, 12], ['Eggs24', 64, 7], ['Eggs25', 14, 7]], [['Oside', 56, 25], ['Oside', 60, 23], ['Oside2', 54, 12], ['Oside2', 45, 41], ['Oside3', 45, 7], ['Oside3', 24, 43], ['Oside4', 24, 3], ['Oside4', 27, 38], ['Oside5', 27, 9], ['Oside5', 24, 31], ['Oside6', 24, 9]],
    [['Cent', 54, 29], ['Cent', 30, 34], ['Cent2', 55, 29], ['Cent2', 80, 34], ['Cent3', 66, 24], ['Cent3', 40, 9], ['Cent3', 30, 32], ['Cent4', 66, 24], ['Cent4', 76, 9], ['Cent4', 100, 32], ['Cent5', 77, 12], ['Cent5', 84, 20], ['Cent5', 100, 10], ['Cent6', 78, 12], ['Cent6', 30, 5]],
    [['Cent', 57, 20], ['Cent', 56, 12], ['Cent2', 60, 20], ['Cent2', 61, 12]],
    [['Cent', 76, 9], ['Cent', 100, 26], ['Cent2', 77, 12], ['Cent2', 84, 20], ['Cent2', 100, 10], ['Cent3', 78, 12], ['Cent3', 30, 5]],
    [['Priso1', 49, 8], ['Priso12', 51, 8], ['Priso13', 49, 28], ['Priso14', 51, 24], ['Priso14', 95, 30], ['Priso16', 95, 9], ['Priso15', 49, 15], ['Priso16', 51, 15], ['Priso13', 38, 13], ['Priso12', 51, 21]],
    [['Priso2', 49, 8], ['Priso22', 51, 8], ['Priso22', 60, 19], ['Priso23', 49, 28], ['Priso23', 48, 8], ['Priso24', 53, 11], ['Priso24', 79, 27], ['Priso25', 81, 27], ['Priso25', 90, 31], ['Priso27', 90, 9], ['Priso26', 49, 15], ['Priso27', 51, 15]],
    [['Blcny1', 63, 17], ['Blcny12', 66, 19], ['Blcny1', 20, 10], ['Blcny13', 20, 32], ['Blcny12', 70, 12], ['Blcny14', 70, 32], ['Blcny12', 100, 12], ['Blcny15', 100, 30], ['Blcny13', 43, 20], ['Blcny14', 46, 20], ['Blcny13', 20, 10],
        ['Blcny16', 20, 36], ['Blcny14', 76, 20], ['Blcny15', 80, 20], ['Blcny15', 110, 10], ['Blcny18', 110, 34], ['Blcny17', 46, 20], ['Blcny18', 80, 20]], [], [],
    [['Blcny2', 63, 17], ['Blcny22', 66, 19], ['Blcny2', 20, 10], ['Blcny23', 20, 32], ['Blcny22', 70, 12], ['Blcny24', 70, 32], ['Blcny22', 100, 12], ['Blcny25', 100, 30], ['Blcny23', 43, 20], ['Blcny24', 46, 20], ['Blcny24', 76, 20], ['Blcny25', 80, 20]],
    [['Hell2', 78, 13], ['Hell22', 13, 13]], [['Hell3', 58, 13], ['Hell32', 14, 13], ['Hell32', 58, 12], ['Hell33', 14, 12]], [], []][CHAPTER - 1];
const PARTS = [[], ['Eggs', 'Eggs2', 'Eggs3'], ['Weed', 'Weed2', 'Weed3', 'Weed4'], ['Weed', 'Weed2', 'Weed3'], FIRST.map((_, i) => part(i)), ['Sand', 'Sand2', 'Sand3', 'Sand4'],
    ['Sand', 'Sand2', 'Sand3', 'Sand4', 'Sand5', 'Sand6'], ['Sand', 'Sand2', 'Sand3', 'Sand4', 'Sand5'], [], [], ['MazeM', 'MazeM2', 'MazeM3', 'MazeM4'], [], ['River', 'River2', 'River3', 'River4'], [], ['Eggs2', 'Eggs22', 'Eggs23', 'Eggs24', 'Eggs25'], ['Oside', 'Oside2', 'Oside3', 'Oside4', 'Oside5', 'Oside6'],
    ['Cent', 'Cent2', 'Cent3', 'Cent4', 'Cent5', 'Cent6'], ['Cent', 'Cent2'], ['Cent', 'Cent2', 'Cent3'], ['Priso1', 'Priso12', 'Priso13', 'Priso14', 'Priso15', 'Priso16'], ['Priso2', 'Priso22', 'Priso23', 'Priso24', 'Priso25', 'Priso26', 'Priso27'],
    ['Blcny1', 'Blcny12', 'Blcny13', 'Blcny14', 'Blcny15', 'Blcny16', 'Blcny17', 'Blcny18'], [], [], ['Blcny2', 'Blcny22', 'Blcny23', 'Blcny24', 'Blcny25', 'Blcny26', 'Blcny27', 'Blcny28'], ['Hell2', 'Hell22'], ['Hell3', 'Hell32', 'Hell33'], [], []][CHAPTER - 1];
const PLACES = Object.keys(SPOTS), LONG = PLACES.filter(place => SPOTS[place].length > 4), QUIT = [7, 3];     // in the pause, at the title
const PROGRAM = 0x8500, TOP = 0xf5f0, ABOVE = 0x500, STACK = 0x100, TILE = 0x2000;
const OTHERS = [[0xf560, 0x90], [0xf500, 0x60], [0xf578, 0x78], [0xf500, 0x78], [0xf578, 0x78], [0xf550, 0x28], [0xf578, 0x78], [0xf500, 0x78], [0xf578, 0x78], [0xf500, 0x78], [0xf578, 0x78], [0xf500, 0x78], [0xf578, 0x78], [0xf500, 0x78], [0xf578, 0x78], [0xf500, 0x78], [0xf578, 0x78], [0xf500, 0x78], [0xf578, 0x78], [0xf500, 0x78], [0xf578, 0x78], [0xf528, 0x50], [0xf550, 0xa0], [0xf500, 0xc8], [0xf578, 0x78], [0xf500, 0xc8], [0xf578, 0x78], [0xf500, 0xc8], [0xf578, 0x78]][CHAPTER - 1]; // what other chapters keep

let seed = +process.argv[2] || 1;
const seconds = +process.argv[3] || 600, random = n => { seed = Math.imul(seed, 1103515245) + 12345 >>> 0; return (seed >>> 8) % n; };
const one = list => list[random(list.length)];
const m = story(), s = m.symbols, log = [];
let above = m.peek(TOP, ABOVE);
// Chapter 10 goes on from either record of chapter 9, and the other of them is behind its own saves.
const kept = () => Buffer.concat([m.peek(...OTHERS), ...CHAPTER === 22 ? [m.peek(0xf5c8, 0x28)] : CHAPTER === 23 ? [m.peek(0xf500, 0x28)] : []]), others = kept(), below = m.peek(0x8000, PROGRAM - STACK - 0x8000);
const word = name => m.ram(name) | m.ram(name, 1) << 8;
let holds = 0;
// A big picture that there is not would be as wide as whatever stands there.
const BIGS = CHAPTER === 1 ? 0 : fs.readFileSync(path.join(__dirname, `../build/${CHAPTER}/area.inc`), 'latin1').match(/^BigPictures.*?\n(?=\w)/ms)[0].replace(/;.*/g, '').match(/\b\d+\b/g).length / 3;
let noPicture = null;
if (BIGS) m.onExec('DrawBig', () => { const picture = m.reg('acc'); if (picture < s.BIGPICTURE || picture >= s.BIGPICTURE + BIGS) noPicture = picture; });
let problems = 0, seams = 0, rooms = 0, way = 0, asked = false, stack = null, unseen = 0;
const wrong = text => {
    if (++problems < 9) console.log(`${text}, in ${stages[m.ram('Stage')]} at ${m.ram('TileX')},${m.ram('TileY')}\n    after ${log.slice(-6).join(' ')}`);
};
const CROSSES = s.HASTHISHOME ? 'HasThisHome' : 'Crosses';
if (s[CROSSES.toUpperCase()]) m.onExec(CROSSES, () => { seams++; });

// Yes to the question in the east leaves the game for BASIC, which finds the next tape's line, and so does the end of a chapter. Then it is started again.
let left = false, lefts = 0, masked = 0, fights = 0;
function comeBack() {
    m.press();
    m.runMs(400);
    const waits = m.peek(0xffaa, 1 + 2 * 32), line = String.fromCharCode(...waits.filter((_, i) => i % 2 === 1)).slice(0, waits[0]);
    if (line !== `CLOADM"${TAPES[CHAPTER === 20 ? 22 : CHAPTER + 1]}":CALL34051\r`) wrong(`left with ${line}`);
    m.write(0xffaa, above.subarray(0xffaa - TOP, 0xffaa - TOP + waits.length));
    left = false;
    lefts++;
    m.restart({left: true});
    m.runMs(1500);
    above = m.peek(TOP, ABOVE);                          // the ROM has kept its clock meanwhile
}

const CURLY = names.kinds[180];
let along = false, walled = 0, weak = false, stays = 0, floods = 0;
const word2 = n => m.ram('Things', 16 * n) | m.ram('Things', 16 * n + 1) << 8;
// Where she is about; the one at the beginning of the nest, who has not joined him, is another.
const friends = () => [...Array(s.MOSTTHINGS).keys()].filter(n => m.ram('Things', 16 * n) === CURLY && m.ram('Things', 16 * n + 9));
function lookAtHer(time) {
    const all = friends();
    if (all.length !== 1) { wrong(`${all.length} of her`); along = false; return; }
    const at = 16 * all[0], [x, y] = [2, 4].map(o => Math.round((m.ram('Things', at + o) | m.ram('Things', at + o + 1) << 8) / 512));
    m.call('AttrAt', {bc: x << 8 | y & 255});
    walled = (m.result.acc & 0xdf) === 0x41 ? walled + time : 0;
    if (walled > 3000) { wrong(`she is in rock at ${x},${y}`); walled = 0; }
}

function goElsewhere() {
    const place = CHAPTER === 19 && !random(3) ? 'Mapi' : one(LONG.length && random(2) ? LONG : PLACES), spot = one(SPOTS[place]);
    begin(...SEAMS.length && place !== 'Mapi' && !random(3) ? one(SEAMS) : [place, ...spot]);
}
function begin(place, x, y) {
    const has = names.flags.map((_, i) => i).filter(i => i && random(2)), old = has.some(i => ['arms1', 'arms4'].includes(names.flags[i]));
    knew = null;
    m.setFlags(has.filter(i => !(old && names.flags[i] === 'arms13')));                                         // the Spur is made of the Polar Star
    m.call('OnEND');
    const values = {Hidden: 0, Faded: 0, GunLevel: 1 + random(3), GunEnergy: 0};
    // Any of the three weapons in his hand, with or without the others.
    if (CHAPTER > 2) Object.assign(values, {Armed: random(3), ShellLevel: random(4), ShellEnergy: 0, FireLevel: random(4), FireEnergy: 0, Shells: 50, MostShells: 50});
    if (CHAPTER > 5) values.Rounds = random(2) && 1 + random(101);                                               // the Machine Gun
    if (CHAPTER > 7) Object.assign(values, {Armed: random(4), BladeLevel: random(4), BladeEnergy: 0});
    if (CHAPTER > 8) {
        // The Snake is there instead of two, and one of the two he always has.
        const levels = [(m.ram('Flags', s.FLAGARMS1 >> 3) >> (s.FLAGARMS1 & 7) & 1) ? 0 : 1 + random(3), random(4), 1 + random(3), random(4)];
        const armed = one([0, 1, 2, 3].filter(i => levels[i])), first = armed % 3 + (armed > 2 ? 2 : 0);
        Object.assign(values, {Armed: armed, GunLevel: levels[armed], ShellLevel: levels[(first + 1) % 3], FireLevel: levels[(first + 2) % 3], BladeLevel: levels[armed > 2 ? 2 : 3]});
        if (!levels[0]) values.Rounds = 0;
    }
    if (m.ram('Life') < 20) Object.assign(values, {Life: 30, MaxLife: 30});
    for (const [name, value] of Object.entries(values)) m.poke(name, value);
    m.call('EnterStage', {acc: stages.indexOf(place), bc: x << 8 | y});
    // In the Labyrinth's part B half the time in one of its two fights, in the Observation Room in that with the Sisters, and in the Storage in Ma Pignon's.
    const fight = [10, 15, 19].includes(CHAPTER) && random(2) && {MazeW: [302, [], [680, 731]], MazeS: [320, [680, 740, 761], [762, 763, 764, 765, 766]], EggR2: [302, [], [920, 921]], Mapi: [400, [1041, 1044, 1563, 'item33'], [1564, 1045, 1046, 'item34']]}[place];
    if (fight) {
        const [number, set, clear] = fight, is = names.flags.map((flag, i) => i && !clear.includes(flag) && (set.includes(flag) || m.ram('Flags', i >> 3) >> (i & 7) & 1) ? i : 0);
        m.setFlags(is.filter(i => i));
        m.call('EnterStage', {acc: stages.indexOf(place), bc: x << 8 | y});
        m.poke('ScriptOn', 0);
        m.call('StartEvent', {acc: [...names.events.Head, ...names.events[place]].indexOf(number)});
        // Half of these fights come to their end.
        if (CHAPTER === 15 || CHAPTER === 19) { weak = !random(2); stays = 500; }
        fights++;
    }
    // At the door of Egg No. 00 half the time it already asks.
    if (CHAPTER === 15 && place === 'Eggs25' && x === 70 && random(2)) { m.poke('ScriptOn', 0); m.call('StartEvent', {acc: [...names.events.Head, ...names.events.Eggs2].indexOf(108)}); }
    // In the base half the time in the fight with the Core, or in the flood after it, with the rope or without.
    if (CHAPTER === 12 && place === 'Almond' && random(2)) {
        const after = !random(3), set = [821, 823, 825, 827, ...random(2) ? ['item30'] : []], clear = [820, 822, 824, 826, 828, 829, 830, 831, 835, 836, 837, 4000];
        m.setFlags(names.flags.map((flag, i) => i && !clear.includes(flag) && (set.includes(flag) || m.ram('Flags', i >> 3) >> (i & 7) & 1) ? i : 0).filter(i => i));
        m.call('EnterStage', {acc: stages.indexOf(place), bc: (after ? 57 : 53) << 8 | 13});
        m.poke('ScriptOn', 0);
        m.call('StartEvent', {acc: [...names.events.Head, ...names.events[place]].indexOf(450)});
        weak = after;                                                                  // it is as good as beaten, and he lives on to the end
        if (after) { m.poke('Life', 200); m.poke('MaxLife', 200); }
        stays = after ? 1200 : 300;
        fights++;
    }
    // Half the time Ironhead is as good as beaten.
    if (CHAPTER === 13 && place === 'Stream') { weak = !random(2); stays = 300; fights++; }
    // In the Demon's hall half the time he has not beaten it, and half of those times it is nearly beaten.
    if (CHAPTER === 21 && place === 'Priso22' && y < 13 && random(2)) {
        m.setFlags(names.flags.map((flag, i) => i && ![1320, 1321].includes(flag) && m.ram('Flags', i >> 3) >> (i & 7) & 1 ? i : 0).filter(i => i));
        m.call('EnterStage', {acc: stages.indexOf(place), bc: 72 << 8 | 11});
        weak = !random(2); stays = 300; fights++;
    }
    // In the Throne Room half the time Misery is not beaten: she has most of her life, or little.
    if (CHAPTER === 22 && place === 'Ring1' && random(4)) {
        m.setFlags(names.flags.map((flag, i) => i && flag !== 1250 && m.ram('Flags', i >> 3) >> (i & 7) & 1 ? i : 0).filter(i => i));
        m.call('EnterStage', {acc: stages.indexOf(place), bc: (random(2) ? 25 : 20) << 8 | 9});
        weak = !random(2); stays = 300; fights++;
    }
    // At the King's Table most of the time the Doctor is not beaten yet: before his talk, or in the fight with either of his shapes.
    if (CHAPTER === 23 && random(5)) {
        const how = random(3);
        m.setFlags(names.flags.map((flag, i) => i && flag !== 1270 && flag !== 1271 && m.ram('Flags', i >> 3) >> (i & 7) & 1 ? i : 0).filter(i => i));
        m.call('EnterStage', {acc: stages.indexOf(place), bc: 20 << 8 | 10});
        weak = !random(2); stays = 300; fights++;
        if (how) {                                                                     // as events 502 and 410 leave it
            const slot = event => 16 * [...Array(s.MOSTTHINGS).keys()].find(k => m.ram('Things', 16 * k + 1) === [...names.events.Head, ...names.events[place]].indexOf(event) && (event !== 420 || !m.ram('Things', 16 * k)));
            const at = slot(how === 1 ? 410 : 420), gone = [400, ...how === 2 ? [410] : []].map(slot), spot = m.peek(m.address('Things') + at, 16);
            for (const [name, value] of Object.entries({Slot: [m.address('Things') + at & 255, m.address('Things') + at >> 8], MyX: [...spot.subarray(2, 4)], MyY: [...spot.subarray(4, 6)], MyEvent: spot[1], MyBits: spot[6], MyFlag: spot[7]})) m.poke(name, value);
            m.call('BecomeKind', {acc: names.kinds[how === 1 ? 263 : 267]});
            m.call('StoreMe');
            m.poke('Things', 2, at + 9);
            for (const one of gone) m.poke('Things', Array(16).fill(0), one);
            m.setFlags([...names.flags.keys()].filter(i => i && (names.flags[i] === 1271 || m.ram('Flags', i >> 3) >> (i & 7) & 1)));
        }
    }
    // On the falling Balcony half the time in one of its scenes: the helicopter, Sue at the tower and at the edge, the leap, and the sky.
    if (CHAPTER === 25 && place.startsWith('Blcny') && random(2)) {
        const [piece, x, y, event] = one([['Blcny2', 57, 19, 300], ['Blcny22', 118, 10, 310], ['Blcny2', 10, 13, 330], ['Blcny2', 1, 20, 400], ['Blcny23', 11, 2, 500]]);
        m.setFlags(names.flags.map((flag, i) => i && ![1391, 1392].includes(flag) && (flag === 1390 ? event !== 300 : m.ram('Flags', i >> 3) >> (i & 7) & 1) ? i : 0).filter(i => i));
        m.call('EnterStage', {acc: stages.indexOf(piece), bc: x << 8 | y});
        m.poke('ScriptOn', 0);
        m.call('StartEvent', {acc: [...names.events.Head, ...names.events.Blcny2].indexOf(event)});
        stays = 300; fights++;
    }
    // In Black Space most of the time they fight already, in any act, with much or little left.
    if (CHAPTER === 24 && random(5)) {
        const how = random(4);
        m.setFlags(names.flags.map((flag, i) => i && flag !== 1340 && m.ram('Flags', i >> 3) >> (i & 7) & 1 ? i : 0).filter(i => i));
        m.call('EnterStage', {acc: stages.indexOf(place), bc: (how ? 28 : 14) << 8 | 12});
        weak = !random(2); stays = 300; fights++;
        if (how) {                                                                     // as event 502 leaves it
            const at = event => [...names.events.Head, ...names.events[place]].indexOf(event), slot = event => 16 * [...Array(s.MOSTTHINGS).keys()].find(k => m.ram('Things', 16 * k + 1) === at(event));
            m.runMs(200);
            m.settle();
            for (const [event, type] of [[400, 283], [410, 284]]) {
                const here = slot(event), spot = m.peek(m.address('Things') + here, 16);
                for (const [name, value] of Object.entries({Slot: [m.address('Things') + here & 255, m.address('Things') + here >> 8], MyX: [0, (event === 400 ? 30 : 23) * 2], MyY: [0, 24], MyEvent: spot[1], MyBits: spot[6], MyFlag: spot[7]})) m.poke(name, value);
                m.call('BecomeKind', {acc: names.kinds[type]});
                m.call('StoreMe');
                m.poke('Things', 6, here + 9);
            }
            for (const event of [420, 440, 441, 500]) { const here = slot(event); if (here >= 0) m.poke('Things', 0, here); }
            const core = 16 * [...Array(s.MOSTTHINGS).keys()].find(k => m.ram('Things', 16 * k) === names.kinds[1310]);
            m.poke('Things', 1, core + 9);
            m.runMs(100);
            m.settle();
            m.poke('Things', [3, 6, 7][how - 1], core + 9);
        }
    }
    // Ballos mostly fights: as he comes in, or as a ball in any act, with much or little left.
    if ((CHAPTER === 28 && place === 'Ballo1' || CHAPTER === 29) && random(5)) {
        m.call('EnterStage', {acc: stages.indexOf(place), bc: x << 8 | y});
        m.poke('ScriptOn', 0);
        m.call('StartEvent', {acc: [...names.events.Head, ...names.events[place]].indexOf(95)});
        weak = !random(2); stays = 300; fights++;
        if (CHAPTER === 29 && random(3)) {
            for (let i = 0; i < 60 && m.ram('ScriptOn'); i++) { m.runMs(300); m.settle(); }
            const act = one([1, 6, 10, 13, 16, 17, 20, 22, 24, 25, 32]);
            if (act > 12) m.poke('OrbLife', [weak ? 5 : 200, 0]);
            const ball = 16 * [...Array(s.MOSTTHINGS).keys()].find(k => m.ram('Things', 16 * k) === names.kinds[1360]);
            m.poke('Things', act, ball + 9);
            m.poke('OrbWait', [0, 0]);
        }
    }
    // In its part C Curly mostly goes with him, as after event 92.
    along = CHAPTER === 11 && PARTS.includes(place) && random(4) > 0;
    if (along) {
        const n = friends()[0] ?? [...Array(s.MOSTTHINGS).keys()].find(k => !word2(k)), her = m.address('Things') + 16 * n;
        if (friends().length) m.write(her + 9, [20]);
        else m.write(her, [CURLY, 0, ...m.peek(m.address('SelfX'), 2), ...m.peek(m.address('SelfY'), 2), s.BUSY, 0, 0, 20, 0, 0, 0, 0, 0, 0]);
        walled = 0;
    }
    log.push(`[${place} ${x},${y}${fight ? ' fight' : ''}${along ? ' with her' : ''}]`);
    rooms++;
}
// In the Plantation everything goes along from piece to piece or stays behind: what is there twice, came back from the dead, or is nowhere at all.
// Nor may a flag go while no event runs: every seam of the Last Cave once wiped the first sixteen.
const gone = new Set();
let astray = [], knew = null;
if (CHAPTER > 16) {
    const slots = () => s.ORIGINS ? m.peek(m.address('Origins'), s.MOSTTHINGS) : Buffer.alloc(s.MOSTTHINGS);       // Black Space is one room
    m.onExec('SpawnThings', () => gone.clear());
    // What is left of a beaten Bute falls, and is nobody's any more.
    for (const name of ['RemoveMe', 'ButeFalls']) if (s[name.toUpperCase()]) m.onExec(name, () => { const origin = slots()[(word('Slot') - m.address('Things')) / 16]; if (origin) gone.add(origin); });
    m.onExec('GameLoop', () => {
        const knows = m.ram('ScriptOn') || m.ram('AtTitle') || m.ram('Paused') ? null : Buffer.from(m.peek(m.address('Flags'), s.FLAGCOUNT + 7 >> 3));
        if (knew && knows && knew.some((byte, i) => byte & ~knows[i])) astray.push(`flags went from ${knew.toString('hex')} to ${knows.toString('hex')}`);
        knew = knows;
        if (m.ram('AtTitle') || !PARTS.includes(stages[m.ram('Stage')])) return;
        const all = [...slots()].filter(origin => origin), there = new Set(all);
        if (there.size < all.length) astray.push('there twice');
        if (all.some(origin => gone.has(origin))) astray.push('back from the dead');
        if (m.ram('RestWaits') || m.ram('ScriptOn')) return;
        const taken = m.peek(m.address('Taken'), 2 * (s.THINGSPLACED + 7 >> 3)), is = n => taken[n >> 3] >> (n & 7) & 1;
        const STAYED = CHAPTER === 21 ? s.THINGSPLACED + 7 & ~7 : s.THINGSPLACED;                     // there these marks begin with a byte of their own
        for (let n = 0; n < s.THINGSPLACED; n++) if (is(n) && !is(n + STAYED) && !there.has(n + s.FIRSTTAKEN) && !gone.has(n + s.FIRSTTAKEN)) astray.push(`${n} is lost`);
    });
}
// The things of this part of the corridor that never came. Those with a flag may stay away.
function missing() {
    const part = PARTS.indexOf(stages[m.ram('Stage')]);
    if (part < 0 || CHAPTER === 9 || CHAPTER === 10 || CHAPTER > 16 || m.ram('RestWaits')) return [];
    if (CHAPTER === 11 && !!m.ram('HeWasAbove') !== m.ram('TileY') < s.LOWESTHALL) return [];                   // they come in the next frame
    const list = word('StageThings') + (CHAPTER < 4), first = s.FIRSTTAKEN + m.ram('Seams', 5 * part);           // after their count
    let at = list;
    return Array.from({length: CHAPTER < 4 ? m.peek(list - 1, 1)[0] : m.ram('MapThings')}, (_, i) => i).filter(i => {
        const [, row, kind, , waits] = m.peek(at, 6), short = CHAPTER > 4 && row > 127, flag = short ? 0 : waits, number = first + i;
        at += short ? 3 : 6;                                                                                     // see SpawnNext
        // In the nest what lives in the lowest hall is there while he is, and the rest while he is not.
        if (CHAPTER === 11 && kind !== names.kinds[180] && (short ? row & 63 : row) < s.LOWESTHALL !== m.ram('TileY') < s.LOWESTHALL) return false;
        return !flag && !(m.ram('Flags', (number >> 3) + ([5, 11, 13, 15].includes(CHAPTER) ? s.TAKEN - s.FLAGS - s.FIRSTTAKEN / 8 : 0)) >> (number & 7) & 1);
    });
}
for (let time = 0; time < seconds * 1000;) {
    m.settle();
    const [title, paused] = [m.ram('AtTitle'), m.ram('Paused')];
    if (weak && !title) for (let i = 0; i < s.MOSTTHINGS; i++) if (m.ram('Things', 16 * i) === names.kinds[CHAPTER === 22 ? 247 : CHAPTER === 23 ? 263 : CHAPTER === 21 ? 276 : CHAPTER === 19 ? 313 : CHAPTER === 13 ? 1400 : 1300] && m.ram('Things', 16 * i + 15) > 3) m.poke('Things', 3, 16 * i + 15);
    if (weak && CHAPTER === 24 && !title) for (const [type, more] of [[1310, 'CoreMore'], [283, 'MiseryMore'], [284, 'SueMore']]) for (let i = 0; i < s.MOSTTHINGS; i++) if (m.ram('Things', 16 * i) === names.kinds[type] && m.ram('Things', 16 * i + 15) > 3 && m.ram('Things', 16 * i + 9) > 2) { m.poke('Things', 3, 16 * i + 15); m.poke(more, 0); }
    if (weak && CHAPTER === 23 && !title) for (let i = 0; i < s.MOSTTHINGS; i++) if ([263, 267].some(type => m.ram('Things', 16 * i) === names.kinds[type]) && m.ram('Things', 16 * i + 15) > 3) { m.poke('Things', 3, 16 * i + 15); m.poke('LifeToCome', 0); }
    if (weak && [19, 22].includes(CHAPTER) && m.ram('LifeToCome') < 255) m.poke('LifeToCome', 0);
    if (weak && CHAPTER === 15 && word('SistersLife') > 9) m.poke('SistersLife', [9, 0]);
    if (weak && CHAPTER < 19 && m.flag('item21')) { weak = false; stays = 60; floods++; }
    if (title) weak = false;
    if (stays && !title) stays--;
    else if (!random(50) && !title && !paused && !m.ram('MapRow')) goElsewhere();
    if (!random(40)) way = one([0, LEFT, RIGHT, LEFT, RIGHT]);
    if (CHAPTER > 13) holds = holds > 0 ? holds - 1 : random(30) ? 0 : 1 + random(20);                         // the Spur loads
    const keys = {direction: way && random(3) ? way : one([0, LEFT, RIGHT, UP, DOWN, LEFT | UP, RIGHT | UP, LEFT, RIGHT, RIGHT]),
        jump: !random(3), fire: holds > 0 || !random(3), pause: !random(25), map: !random(25), keys: random(12) ? [] : [one(['A', 'S'])]};
    if (paused || keys.pause || asked || title) keys.direction = 0;               // Down and jump would quit
    asked = keys.pause;
    if ((paused || title) && m.ram('Chosen') === QUIT[title ? 1 : 0]) keys.jump = false;
    const long = one([30, 64, 100, 200, 400, 900]);
    log.push(`${keys.direction.toString(16)}${keys.jump ? 'j' : ''}${keys.fire ? 'f' : ''}${keys.pause ? 'p' : ''}${keys.map ? 'm' : ''}${keys.keys}:${long}`);
    m.press(keys);
    m.runMs(long);
    time += long;
    left = m.gone();
    if (left) { comeBack(); continue; }
    masked = Math.max(masked, m.maskedMax);
    m.settle();                                                                      // throws if the game hangs

    if (noPicture !== null) { wrong(`picture ${noPicture} is drawn, and there are ${s.BIGPICTURE + BIGS - 1}`); noPicture = null; }
    const sp = m.reg('sp');
    if (sp !== (stack ??= sp)) {
        m.runMs(600);                                                                // deeper only while he goes out to the next tape
        if ((left = m.gone())) { comeBack(); continue; }
        wrong(`the stack is at ${sp.toString(16)}`);
    }
    if (!kept().equals(others)) wrong('the other chapter\'s saves are changed');
    if (!m.peek(0x8000, below.length).equals(below)) wrong('memory under the stack is changed');
    if (m.peek(TOP, ABOVE).some((byte, i) => byte !== above[i] && !(i >= 15 && i < 18))) wrong('the ROM\'s memory is changed');      // but for the timer's hook
    const [x, y, playing] = [m.ram('TileX'), m.ram('TileY'), !m.ram('AtTitle') && !m.ram('ScriptOn')];
    if (!m.ram('AtTitle') && !(CHAPTER > 15 && m.ram('ScriptOn') && [...PARTS, 'Fall'].includes(stages[m.ram('Stage')])) && (x >= m.ram('MapWidth') || y >= m.ram('MapHeight') || word('OffsetX') >= TILE || word('OffsetY') >= TILE)) wrong('he is nowhere');
    if (CHAPTER > 1 && !m.ram('Paused') && missing().length) wrong(`${missing().length} things are missing`);
    if (astray.length) { wrong([...new Set(astray)].join()); astray = []; }
    if (m.ram('Life') > m.ram('MaxLife')) wrong('too much life');
    const spur = CHAPTER > 13 && !m.ram('Armed') && m.flag('arms13');
    if (m.ram('Life') && m.ram('GunLevel') && m.ram('GunEnergy') >= [10, 20, CHAPTER > 2 && m.ram('Armed') === 2 ? 21 : 11].map((n, i) => spur ? [40, 60, 201][i] : CHAPTER > 7 && m.ram('Armed') === 3 ? CHAPTER > 15 && m.flag(1372) ? 2 : [30, 60, 1][i] : CHAPTER > 9 && m.ram('Armed') === 1 && (m.ram('Flags', s.FLAG766 >> 3) >> (s.FLAG766 & 7) & 1) ? [30, 60, 11][i] : CHAPTER > 5 && (m.ram('Rounds') && !m.ram('Armed') || CHAPTER > 8 && m.ram('Armed') === 2 && (m.ram('Flags', s.FLAGARMS1 >> 3) >> (s.FLAGARMS1 & 7) & 1)) ? [30, 40, 17][i] : n)[m.ram('GunLevel') - 1]) wrong(`energy ${m.ram('GunEnergy')} at level ${m.ram('GunLevel')} of weapon ${m.ram('Armed')}`);
    if (m.ram('AtTitle') || !PARTS.includes(stages[m.ram('Stage')])) along = false;
    if (along && playing && !m.ram('Paused') && !m.ram('MapRow')) lookAtHer(long);
    // Balrog takes hold of him for two seconds, in the Barr and in the Boulder Chamber.
    unseen = playing && m.ram('Hidden') && !m.ram('Paused') ? unseen + long : 0;
    if (unseen > (['Barr', 'MazeS'].includes(stages[m.ram('Stage')]) ? 3500 : 0)) wrong('he stays unseen');
    for (const name of ['Faded', 'NoControl', 'Frozen', 'Message']) if (playing && m.ram(name)) wrong(`${name} stays`);
    if (playing && !m.ram('Paused') && !m.ram('MapRow') && !(CHAPTER < 4 && word('Watched')) && !(CHAPTER === 6 && !m.ram('TalkGone'))) {
        const across = word('SelfX') / 64 - word('CameraX'), down = word('SelfY') / 64 - 8 * m.ram('CameraY');
        // In part 11D the thing that the view goes with has its turn in every second frame, and only then there is a picture.
        if (!(CHAPTER === 29 && m.ram('FrameCount') & 1) && (across < -7 || across > 95 || down <= -8 || down >= 64)) wrong(`not in the view: ${across}, ${down}`);
        const sent = m.peek(s.LCDSHADOW, 768);
        for (let row = 0; row < 64; row += 5) for (let column = 0; column < 96; column += 3) {
            if (m.pixel(column, row) !== (sent[(row >> 3) * 96 + column] >> (row & 7) & 1)) { wrong('the LCD shows something else'); row = 64; break; }
        }
    }
}
if (m.prematureWrites) wrong('the LCD is written to while it is busy');
if (masked > 200) wrong(`${masked} cycles without interrupts`);
console.log(`Seed ${process.argv[2] || 1}, ${seconds} seconds, ${rooms} rooms, ${seams} times over a seam, ${lefts} times out to the next tape, ${fights} fights${floods ? `, ${floods} floods` : ''}: ${problems || 'no'} problems`);
process.exit(problems ? 1 : 0);
