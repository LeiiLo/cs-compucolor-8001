import html
G=[("The ones you are most likely to notice",[
("11D","Ballos' last forms run slower than they should: 10 to 24 % with the ring of eyes, 24 to 41 % at the very end, at 5 to 7 pictures a second."),
("11B","Just before the Heavy Press hall, a big crowd of flying enemies and other crowded places can slow the game by up to 36 % for about five seconds."),
("6B, 10C, 11A","Where very much goes on at once, the game slows by 10 to 30 % for a few seconds, so that the picture does not stand still."),
("11E","The credits have no silhouettes and no little people beside the names, the line-up has no picture behind it, Balrog flies without the helicopter and the dragon, and the film of the island is missing."),
("10D","The flight and the credits are told in words. Sue's run at the tower happens out of sight."),
("10C","Fewer fish at once in the Undead Core fight, and each turns less often. The Core moves in steps of 8 dots."),
("7A","Only about a third of the creatures that fill the cave after you get the Spur, because there was no room for more."),
("9B","No life bar for the Red Demon, his horns are cut off, and you cannot save on this tape."),
("All","The Bubbler is left out, and the item list shows names without descriptions."),
]),
("Chapters 1 to 3",[
("1","In two places old text stays on screen for about a second. One small event in the Cemetery may be missing."),
("2","No cold breeze at the wall in Egg No. 00. The A and S keys do not close the map. The shield at the end of the corridor also stops Igor; in the original he can walk out through it."),
("3B","Two invisible triggers sit one tile too high, one of them in the cage room. A frog sometimes hops down a little early."),
("3C","Chaco's bed can give you the Lipstick later than in the original. The bang when the bike starts is left out."),
]),
("Chapters 4 to 6",[
("4A","The meeting in Arthur's House plays once each time the tape is loaded. If you start a new game without loading again, you begin just after it. Omega's shots bounce up to 8 pixels higher or lower."),
("4B","At the edge of the active area a crow can come apart from the skull it carries for a while."),
("5A, 5B","One Gaudi may be worth 15 energy instead of 8. Curly does not go back into her pose at the rock."),
("6A","“Air 100” shows under water even with the Air Tank. The small robot does its part of the story a moment early."),
("6B","A few rock edges are drawn more simply. Some jellyfish hover 1 to 2 tiles further right. With the Missile Launcher at level 3 the picture is choppier than elsewhere."),
]),
("Chapters 7 and 8",[
("7A and before","Kazuma appears in Arthur's House earlier than he should. If a scene starts while you are in mid-air, you may move at half speed for a moment (worked out from the code, never seen)."),
("7B","The bomb's countdown stops while you are in another part of the corridor. A dragon can miss when it breathes across the point where the room is split. Dragons and stalactites that have fallen are gone when you come back. The big stalactite blocks the way back until you shoot it. Saving after the fight has no hop and no smoke. The crest and the bomb are cut off at 16 dots high. The save spot in “Cthulhu's Abode?” is out of reach, as in the original."),
("7C","If you have no Blade you get the Nemesis for nothing. The clock's sign can be read from 8 pixels less far. A Night Spirit can come up to a second late. If you switch off at the worst moment of Kazuma's scene, one of the two can be missing until the scene ends."),
]),
("Chapters 9 and 10",[
("9A","About a fifth more bats. A press that was shot is drawn one dot to the side."),
("9B","The smoke and the shaking start again each time you come back before the chest is opened."),
("10A","If you win, choose Continue and then switch off at a bad moment in the throne room, you go back to your save."),
("10B","At most 27 bats at once, so the later waves are thinner."),
("10C","The title has no shading on the ground."),
("10D","Some large rocks beside a step fall up to a tile further. The third rock is a small one. A few pieces of scenery share a picture."),
]),
("Chapter 11",[
("11A","The clock shows minutes and seconds, no tenths."),
("11B","Archers and stone throwers only start when you are within about 8 tiles. The narrow upper way is choppier than elsewhere. A small press that has fallen in the last hall is gone if you walk about 40 tiles away and come back."),
("11C","The Ballos fight can be 16 % slower for five seconds. No white flashes. The lightning is 88 pixels tall instead of about 74."),
("11D","Half as many butterflies and at most four archers and two swooping ones at once. No after-images and no red drops. Ballos' face is the same on both sides, and what is big moves in steps of 8 dots. The view stays closer to you than in the rest of the game. The wide part of him is solid instead of soft, and you can pass through his brow. Bones and shock waves vanish once they are out of sight. The spikes are part of the scenery, and smoke warns you before they rise. Six spikes do 2 damage instead of 5 once the others rise."),
("11E","The walls close in more slowly, because the text takes longer."),
]),
("Everywhere",[
("All","A key pressed in a very busy moment can count one frame late."),
("All","For one frame the text at the side can mix an old line and a new one."),
("All","Both spellings Grasstown/Grasslands and Chaco/Chako appear, because the revised English script has both."),
("All","The Spur's beam disappears all at once near the edge of the view."),
("All","If the computer is switched off within a few millionths of a second at one certain point, the game can crash when it is switched on again."),
])]
o=['<!DOCTYPE html><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Small differences from the original</title><style>:root{color-scheme:light dark}body{font:16px/1.5 system-ui,sans-serif;max-width:44rem;margin:0 auto;padding:1rem 1rem 3rem}h1{font-size:1.4rem}h2{font-size:1.1rem;margin:1.8rem 0 .4rem}li{list-style:none;display:flex;gap:.8rem;padding:.55rem 0;border-top:1px solid #8885}ul{margin:0;padding:0}b{flex:0 0 4.2rem}.n{opacity:.7}</style><h1>Cave Story for the Model 100: small differences from the original</h1><p>These are the ones I know of. None of them stops you from finishing the game. Tell me the tape and which one if you would like something fixed. Many are there because the tape is full or the machine is too slow, so I may not be able to fix every one.</p>']
n=0
for h,L in G:
    o.append(f'<h2>{h}</h2><ul>')
    for t,x in L: o.append(f'<li><b>{t}</b><span>{html.escape(x)}</span></li>')
    o.append('</ul>')
open('CaveStory-Differences.html','w').write('\n'.join(o))
