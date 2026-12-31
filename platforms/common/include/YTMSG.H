/*****************************************************************************
 *                                                                           *
 *    Yankee Trader                                                 v3.6     *
 *                                                                           *
 *    YTMSG.H   - Numbers of the messages.                                    *
 *                Made from msg/YT.MST by tools/mkmsg.py.                    *
 *                                                                           *
 *    Original author: Alan D. Davenport (QuickBASIC, 1989-1994)             *
 *    C version:       Rick Hadsall, December 2026                           *
 *                                                                           *
 * Copyright (C) 2026 Elwynor Technologies.  All Rights Reserved.            *
 *                                                                           *
 * This program is free software: you can redistribute it and/or modify      *
 * it under the terms of the GNU Affero General Public License as published  *
 * by the Free Software Foundation, either version 3 of the License, or      *
 * (at your option) any later version.                                       *
 *                                                                           *
 * This program is distributed in the hope that it will be useful,           *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of            *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the              *
 * GNU Affero General Public License for more details.                       *
 *                                                                           *
 * You should have received a copy of the GNU Affero General Public License  *
 * along with this program. If not, see <https://www.gnu.org/licenses/>.     *
 *                                                                           *
 ****************************************************************************/

#ifndef YTMSG_H
#define YTMSG_H

#define Y0001 1                        /* YTMerg2 1.15 Untrapped Error ERL=%s*/
#define Y0002 2                        /* Command Repeated%s times -+- Ctrl-R*/
#define Y0003 3                        /* Command Saved -+- Ctrl-R to Re-use */
#define Y0004 4                        /* Ctrl-X to Stop                     */
#define Y0005 5                        /* [ENTER] for more, [E] to end, or [N*/
#define Y0006 6                        /* .YOUR ACCESS TO THIS GAME HAS BEEN */
#define Y0007 7                        /* Please contact your sysop %s %s.   */
#define Y0008 8                        /*                                    */
#define Y0009 9                        /*                                    */
#define Y0010 10                       /*                                    */
#define Y0011 11                       /*                                    */
#define Y0012 12                       /* Time Left:%s                       */
#define Y0013 13                       /* *[ Press any Key ]*                */
#define Y0014 14                       /* Yankee Trader                      */
#define Y0015 15                       /* By Alan Davenport                  */
#define Y0016 16                       /* Copyright (c) 1989,1990,1991,1992,1*/
#define Y0017 17                       /*                                    */
#define Y0018 18                       /* You have been on today.            */
#define Y0019 19                       /* -=*=- %s %s Logged on -=*=-        */
#define Y0020 20                       /* You have been killed by            */
#define Y0021 21                       /* %sThe Xannor!                      */
#define Y0022 22                       /* %smercenaries!                     */
#define Y0023 23                       /* %sa deleted player.                */
#define Y0024 24                       /* You managed to kill yourself on you*/
#define Y0025 25                       /* You will be allowed to play again t*/
#define Y0026 26                       /* %s destroyed your ship!            */
#define Y0027 27                       /* Your ship has been built.          */
#define Y0028 28                       /* Special clearance sale! The Trader'*/
#define Y0029 29                       /* Holds                              */
#define Y0030 30                       /* Fighters                           */
#define Y0031 31                       /* Shields                            */
#define Y0032 32                       /* Ground Forces                      */
#define Y0033 33                       /* Scanning Starmap Database...       */
#define Y0034 34                       /* Owned ports show the name of the ow*/
#define Y0035 35                       /* Distance:%s                        */
#define Y0036 36                       /*  Ore @                             */
#define Y0037 37                       /*  Org @                             */
#define Y0038 38                       /*  Equ @                             */
#define Y0039 39                       /* Sector:%s                          */
#define Y0040 40                       /* ** Earth **                        */
#define Y0041 41                       /* More? [Y]es [N]o [+] Continuous [Y]*/
#define Y0042 42                       /* *** You can't get there without goi*/
#define Y0043 43                       /* [ Sensors Activated ]              */
#define Y0044 44                       /* ** Space-time disruption detected! */
#define Y0045 45                       /* ** WARNING! SECTOR HAS%s MINES! ** */
#define Y0046 46                       /* Port: %s, Selling: %s              */
#define Y0047 47                       /* Planet: %s * Forces:%s             */
#define Y0048 48                       /* You detect the shimmering of a cloa*/
#define Y0049 49                       /* Other Ships:                       */
#define Y0050 50                       /*  - Team:%s                         */
#define Y0051 51                       /*  - Fighters:%s - Shields:%s        */
#define Y0052 52                       /* Fighters in sector:                */
#define Y0053 53                       /* %s (Belong to                      */
#define Y0054 54                       /* The Xannor                         */
#define Y0055 55                       /* %s%s)                              */
#define Y0056 56                       /* Mercenaries                        */
#define Y0057 57                       /* %sYOU)                             */
#define Y0058 58                       /*  Team [%s]                         */
#define Y0059 59                       /* Warps lead to:                     */
#define Y0060 60                       /* %s%s                               */
#define Y0061 61                       /* [ Pause ]                          */
#define Y0062 62                       /* [ End Sensor Scan ]                */
#define Y0063 63                       /* *** WARNING! ***                   */
#define Y0064 64                       /*  Danger Scanner has detected the fo*/
#define Y0065 65                       /* ** Space-time disruption! **       */
#define Y0066 66                       /* **%s SECTOR MINES! **              */
#define Y0067 67                       /* ***%s Fighters Belonging to        */
#define Y0068 68                       /*  * Team [%s]                       */
#define Y0069 69                       /* *** WARP DRIVE DEACTIVATED ***     */
#define Y0070 70                       /* Equ ->                             */
#define Y0071 71                       /* Org ->                             */
#define Y0072 72                       /* Ore ->                             */
#define Y0073 73                       /*  *-[ End of List ]-*               */
#define Y0074 74                       /* Profit of%s                        */
#define Y0075 75                       /*  .                                 */
#define Y0076 76                       /* More? [Y/n]                        */
#define Y0077 77                       /* The titles to%s ports of %s's are n*/
#define Y0078 78                       /*   -  %s was killed!                */
#define Y0079 79                       /*   -  %s killed %s                  */
#define Y0080 80                       /*   -  Took%s ports from %s          */
#define Y0081 81                       /* You destroyed the ship and salvaged*/
#define Y0082 82                       /*  *** %s salvaged the following from*/
#define Y0083 83                       /*   -  Credits:%s                    */
#define Y0084 84                       /*   -  Cruise Missiles:%s            */
#define Y0085 85                       /*   -  Plasma Bolts:%s               */
#define Y0086 86                       /*   -  Ground Forces:%s              */
#define Y0087 87                       /*   -  Sector Mines:%s               */
#define Y0088 88                       /*   - %s empty holds                 */
#define Y0089 89                       /*   - %s holds of ore                */
#define Y0090 90                       /*   - %s holds of organics           */
#define Y0091 91                       /*   - %s holds of equipment          */
#define Y0092 92                       /*   -  NOTHING!                      */
#define Y0093 93                       /* ** Sector is Mined!! **            */
#define Y0094 94                       /* %s hit sector mines in sector%s!   */
#define Y0095 95                       /* There are%s mines here!%s EXPLODE! */
#define Y0096 96                       /* Shields disintegrated!             */
#define Y0097 97                       /* Shields down to%s units!           */
#define Y0098 98                       /* Danger scanner destroyed!          */
#define Y0099 99                       /* Lost%s fighters!                   */
#define Y0100 100                      /* Lost%s%% cloak!                    */
#define Y0101 101                      /* Lost%s Missiles!                   */
#define Y0102 102                      /* Lost%s mines!                      */
#define Y0103 103                      /* Lost%s holds of ore!               */
#define Y0104 104                      /* Lost%s holds of organics!          */
#define Y0105 105                      /* Lost%s holds of equipment!         */
#define Y0106 106                      /* Lost%s empty holds!                */
#define Y0107 107                      /* Shields reduced to%s units!        */
#define Y0108 108                      /* Loading course into misile targetin*/
#define Y0109 109                      /* *** Tracking Report ***            */
#define Y0110 110                      /* Missles self destructed!           */
#define Y0111 111                      /* The missiles are deflected by a bla*/
#define Y0112 112                      /* The Union Police have destroyed the*/
#define Y0113 113                      /* THEM                               */
#define Y0114 114                      /* Sector:%s defended by %s with%s fig*/
#define Y0115 115                      /* The Missiles destroyed%s fighters! */
#define Y0116 116                      /* %s's Missiles destroyed%s fighters */
#define Y0117 117                      /* The missiles hit%s SECTOR MINES in */
#define Y0118 118                      /* %s's Missiles hit sector mines in s*/
#define Y0119 119                      /* The missile%s destroyed%s mine%s!  */
#define Y0120 120                      /*  missiles attacked %s in%s reducing*/
#define Y0121 121                      /* %s's%s                             */
#define Y0122 122                      /* The%s                              */
#define Y0123 123                      /* shields to%s units and destroying%s*/
#define Y0124 124                      /* %s was destroyed!                  */
#define Y0125 125                      /* *** WARNING, %s had sector mines!  */
#define Y0126 126                      /* NOT attacking friendly planet "%s"!*/
#define Y0127 127                      /*  Missiles attacked planet %s in sec*/
#define Y0128 128                      /* Ground forces reduced to%s!        */
#define Y0129 129                      /* Productivity reduced by%s units to%*/
#define Y0130 130                      /* The planet was destroyed!!         */
#define Y0131 131                      /* *** End of Report ***              */
#define Y0132 132                      /* Anti-Cloaking device activated!    */
#define Y0133 133                      /* Waves of electromagnetic disruption*/
#define Y0134 134                      /* %s is uncloaked!                   */
#define Y0135 135                      /* Too bad noone was cloaked anyhow!  */
#define Y0136 136                      /* ...the effect fades.               */
#define Y0137 137                      /* The Xannor have launched%s missiles*/
#define Y0138 138                      /* Fighters remaining:%s              */
#define Y0139 139                      /* Shields reduced to:%s              */
#define Y0140 140                      /* %s shot back with%s missiles at    */
#define Y0141 141                      /* %syou!                             */
#define Y0142 142                      /* %s%s!                              */
#define Y0143 143                      /*  * EMERGENCY WARP ENGAGED! *       */
#define Y0144 144                      /* You enter a wormhole as your engine*/
#define Y0145 145                      /*      * Engine Temperature *        */
#define Y0146 146                      /* [ Normal ][ Danger ][ Overheat ]   */
#define Y0147 147                      /* ================================   */
#define Y0148 148                      /* [                                  */
#define Y0149 149                      /* *                                  */
#define Y0150 150                      /* MELT DOWN!                         */
#define Y0151 151                      /* Your engines are disabled!         */
#define Y0152 152                      /* It will take a solar day to repair */
#define Y0153 153                      /* You are stranded in sector%s.      */
#define Y0154 154                      /* You sigh in relief as you look at y*/
#define Y0155 155                      /* sector%s. However, it takes you%s t*/
#define Y0156 156                      /* [PAUSE]                            */
#define Y0157 157                      /* Collect 1,000,000 credits bonus!   */
#define Y0158 158                      /* Congratulations go to %s who defeat*/
#define Y0159 159                      /* The Mercenary                      */
#define Y0160 160                      /* Loading course into targeting compu*/
#define Y0161 161                      /* Plasma bolts targeted... firing%s m*/
#define Y0162 162                      /* Firing%s!                          */
#define Y0163 163                      /* * Tracking Report *                */
#define Y0164 164                      /* Bolt entering sector%s.%s Megawatts*/
#define Y0165 165                      /* The plasma bolt is deflected by a b*/
#define Y0166 166                      /* The plasma bolts destroyed%s fighte*/
#define Y0167 167                      /* %s's plasma bolts destroyed%s fight*/
#define Y0168 168                      /* %s's Plasma Bolts hit sector mines */
#define Y0169 169                      /*  plasma bolts destroyed%s mines in */
#define Y0170 170                      /*  plasma bolts hit %s in%s reducing */
#define Y0171 171                      /* YOU were destroyed!                */
#define Y0172 172                      /*  plasma bolts hit planet %s in sect*/
#define Y0173 173                      /* Ground forces reduced by%s units to*/
#define Y0174 174                      /* Plasma bolts dissipated.           */
#define Y0175 175                      /* No way! We don't want no trouble fr*/
#define Y0176 176                      /* (Xannoron Movers, We're MOVEers not*/
#define Y0177 177                      /* There is already a planet in that s*/
#define Y0178 178                      /* The stress was too much! PLANET %s */
#define Y0179 179                      /*  *** Planet %s EXPLODED while being*/
#define Y0180 180                      /*  lost%s fighters in the explosion! */
#define Y0181 181                      /* You%s                              */
#define Y0182 182                      /* The Wanderer vanishes from your sen*/
#define Y0183 183                      /* %s moved! (Xannoron Movers, we move*/
#define Y0184 184                      /* This planet has no governor! Hail t*/
#define Y0185 185                      /* Due to the unrest caused by the lac*/
#define Y0186 186                      /* ground forces have been reduced to%*/
#define Y0187 187                      /* This is space traffic control at pl*/
#define Y0188 188                      /* Permission to land is              */
#define Y0189 189                      /* DENIED!                            */
#define Y0190 190                      /*  +++ %s attacked planet %s with%s g*/
#define Y0191 191                      /* Forces engaging!                   */
#define Y0192 192                      /* Your forces remaining  :%s!        */
#define Y0193 193                      /* Ground forces remaining:%s!        */
#define Y0194 194                      /* Planetary defenses destroyed!      */
#define Y0195 195                      /*  +++ %s                            */
#define Y0196 196                      /* You've captured the planet!        */
#define Y0197 197                      /*  +++ %s captured planet %s!        */
#define Y0198 198                      /* Attack Failed! Ground Forces remain*/
#define Y0199 199                      /* Scanning...                        */
#define Y0200 200                      /* Planet: %s Sector:%s               */
#define Y0201 201                      /* None found!                        */
#define Y0202 202                      /* Profits of a two way trade to ports*/
#define Y0203 203                      /* NO trading port in your sector!    */
#define Y0204 204                      /* No ports you can trade with in adja*/
#define Y0205 205                      /* Team  : None                       */
#define Y0206 206                      /* Team  :%s, %s                      */
#define Y0207 207                      /* You are the Captain of team%s!     */
#define Y0208 208                      /* Your team has no captain! You've be*/
#define Y0209 209                      /* Congratulations Captain! See Team M*/
#define Y0210 210                      /* Your Team Captain is: %s!          */
#define Y0211 211                      /*  *** %s QUIT your team on %s at %s!*/
#define Y0212 212                      /*  *** %s joined your team on %s at %*/
#define Y0213 213                      /*  *** %s entered invalid password fo*/
#define Y0214 214                      /* %s destroyed%s of your fighters!   */
#define Y0215 215                      /* Log of messages sent/recieved.     */
#define Y0216 216                      /* Checking for Radio Messages.       */
#define Y0217 217                      /* Message to:                        */
#define Y0218 218                      /*  * From:                           */
#define Y0219 219                      /* The Mercenaries                    */
#define Y0220 220                      /* [Pause]                            */
#define Y0221 221                      /* None Found.                        */
#define Y0222 222                      /* .                                  */
#define Y0223 223                      /* Y a n k e e   T r a d e r   S c o r*/
#define Y0224 224                      /* Last updated at: %s %s             */
#define Y0225 225                      /* Rank  Rank%%        Score        Te*/
#define Y0226 226                      /* ==== ======= ================= ====*/
#define Y0227 227                      /* None                               */
#define Y0228 228                      /* T e a m   R a n k i n g s          */
#define Y0229 229                      /* Rank  Rank%%        Score        Te*/
#define Y0230 230                      /* ==== ======= ================= ====*/
#define Y0231 231                      /* N o n  -  H u m a n   P l a y e r s*/
#define Y0232 232                      /*     The Xannor       Rank%%     The*/
#define Y0233 233                      /* ================== =========  =====*/
#define Y0234 234                      /* Sorry, The supreme ruler has banned*/
#define Y0235 235                      /* You may play%s times daily.        */
#define Y0236 236                      /* You will be allowed to play again t*/
#define Y0237 237                      /* You've played%s times already.     */
#define Y0238 238                      /* That's not 6 digits!               */
#define Y0239 239                      /* Please enter NUMBERS only!         */
#define Y0240 240                      /* The Galactic Lottery Computer picke*/
#define Y0241 241                      /* Sorry, you didn't win this time.   */
#define Y0242 242                      /* You matched                        */
#define Y0243 243                      /*  digits and won                    */
#define Y0244 244                      /*  credits!                          */
#define Y0245 245                      /* %s won%s credits in the lottery!   */
#define Y0246 246                      /* You don't OWN any ports!!!         */
#define Y0247 247                      /* Sending out armored cargo ships to */
#define Y0248 248                      /* Checking galactic bank statement fo*/
#define Y0249 249                      /*  ports with credits...             */
#define Y0250 250                      /*  Credits:%s                        */
#define Y0251 251                      /*  Total:%s                          */
#define Y0252 252                      /* Total ports...:%s                  */
#define Y0253 253                      /* With credits..:%s                  */
#define Y0254 254                      /* Barren ports..:%s                  */
#define Y0255 255                      /* Total credits.:%s                  */
#define Y0256 256                      /* You collected a total of%s credits.*/
#define Y0257 257                      /* You have%s credits in your port acc*/
#define Y0258 258                      /* Sound                              */
#define Y0259 259                      /* %sON                               */
#define Y0260 260                      /* %sOFF                              */
#define Y0261 261                      /* [ Info ]                           */
#define Y0262 262                      /* Name  : %s                         */
#define Y0263 263                      /* Time  :%s                          */
#define Y0264 264                      /* ...................................*/
#define Y0265 265                      /* . Credits.. :%s                    */
#define Y0266 266                      /* . Sector....... :%s                */
#define Y0267 267                      /* .                                  */
#define Y0268 268                      /* . Turns.... :%s                    */
#define Y0269 269                      /* . Holds........ :%s                */
#define Y0270 270                      /* . Fighters. :%s                    */
#define Y0271 271                      /* . Ore.......... :                  */
#define Y0272 272                      /* . Mines.... :%s                    */
#define Y0273 273                      /* . Organics..... :                  */
#define Y0274 274                      /* . Missiles. :%s                    */
#define Y0275 275                      /* . Equipment.... :                  */
#define Y0276 276                      /*  NONE                              */
#define Y0277 277                      /*  Installed                         */
#define Y0278 278                      /* . Scanner.. :%s                    */
#define Y0279 279                      /* . Ports Owned.. :%s                */
#define Y0280 280                      /* . Shields.. :%s                    */
#define Y0281 281                      /*  FAIL                              */
#define Y0282 282                      /* . Cloak Energy. :%s                */
#define Y0283 283                      /* . Forces... :%s                    */
#define Y0284 284                      /* . Plasma Bolts. :%s                */
#define Y0285 285                      /* ...................................*/
#define Y0286 286                      /* *** RADIO MESSAGE FROM SPY %s! The */
#define Y0287 287                      /* The spy detected the shimmering of */
#define Y0288 288                      /* Generating ScoreBoard              */
#define Y0289 289                      /*                                    */
#define Y0290 290                      /* Returning to %s...                 */
#define Y0291 291                      /* Initializing...                    */
#define Y0292 292                      /* Welcome %s!                        */
#define Y0293 293                      /* Entering a new player...           */
#define Y0294 294                      /* I'm sorry but the game is full. Try*/
#define Y0295 295                      /* ***%s %s: New player not allowed - */
#define Y0296 296                      /* Notice: If your ship is dead and yo*/
#define Y0297 297                      /* days, it will be deleted to make ro*/
#define Y0298 298                      /* -=*=- %s %s New Player Entered -=*=*/
#define Y0299 299                      /* Your ship has been destroyed!      */
#define Y0300 300                      /* [ Press any Key ]                  */
#define Y0301 301                      /* <Quit>                             */
#define Y0302 302                      /* Are you sure (Y/N)?                */
#define Y0303 303                      /* Time:%sMain Command (?=Help)?      */
#define Y0304 304                      /* <Display>                          */
#define Y0305 305                      /* <Instructions>                     */
#define Y0306 306                      /* <Help>                             */
#define Y0307 307                      /* [ENTER] - Re-display sector        */
#define Y0308 308                      /* $ - Take Credits from your ports   */
#define Y0309 309                      /* ! - Launch a Cruise Missile        */
#define Y0310 310                      /* A - <A>ttack a player's ship       */
#define Y0311 311                      /* B - <B>uy a Port                   */
#define Y0312 312                      /* C - Ship's <C>omputer              */
#define Y0313 313                      /* D - <D>rop a Sector mine           */
#define Y0314 314                      /* F - Take or leave <F>ighters       */
#define Y0315 315                      /* G - Initiate <G>enesis             */
#define Y0316 316                      /* I - <I>nfo on your ship            */
#define Y0317 317                      /* L - <L>and on or create a planet   */
#define Y0318 318                      /* M - <M>ove to another sector       */
#define Y0319 319                      /* N - Re<N>ame Port                  */
#define Y0320 320                      /* P - Dock at a <P>ort (and trade)   */
#define Y0321 321                      /* Q - <Q>uit game                    */
#define Y0322 322                      /* S - <S>ensors                      */
#define Y0323 323                      /* T - <T>eam menu                    */
#define Y0324 324                      /* V - <V>ersion Info                 */
#define Y0325 325                      /* W - Emergency <W>arp               */
#define Y0326 326                      /* X - Sound Effects On/Off           */
#define Y0327 327                      /* Z - Instructions                   */
#define Y0328 328                      /* + - Fire Plasma Bolt               */
#define Y0329 329                      /* String commands by seperating them */
#define Y0330 330                      /* To place an EXTRA 'hit enter' in a */
#define Y0331 331                      /* Save a command string by placing a */
#define Y0332 332                      /* Then hit Control-R to [R]eplay the */
#define Y0333 333                      /* You may repeat any command up to 20*/
#define Y0334 334                      /* a /R# at the end of your command. R*/
#define Y0335 335                      /* Warps lead to                      */
#define Y0336 336                      /* Move to which sector?              */
#define Y0337 337                      /* That was quick! Felt like we didn't*/
#define Y0338 338                      /* Move into sector%s? [y/N]          */
#define Y0339 339                      /* Cloak at%s%%                       */
#define Y0340 340                      /*  WARNING! CLOAK EXPIRED!           */
#define Y0341 341                      /* One Turn Deducted,%s left.         */
#define Y0342 342                      /* You are a new player.              */
#define Y0343 343                      /* Enter the FULL alias you wish to us*/
#define Y0344 344                      /* Press [ENTER] to use your real name*/
#define Y0345 345                      /* -+>                                */
#define Y0346 346                      /* That ALIAS is NOT allowed. Please c*/
#define Y0347 347                      /* I'm sorry %s, but that Alias is alr*/
#define Y0348 348                      /* %s %s a.k.a. %s                    */
#define Y0349 349                      /* Is this OK (Y/[N])?                */
#define Y0350 350                      /* A *-BLACK HOLE-* grabs you!        */
#define Y0351 351                      /* Fighters:%s /%s                    */
#define Y0352 352                      /* Option? (A,B,D,I,Q,S,T,W,?=Help):? */
#define Y0353 353                      /* Invalid command.                   */
#define Y0354 354                      /* A - <A>ttack                       */
#define Y0355 355                      /* B - <B>ribe Fighters               */
#define Y0356 356                      /* D - <D>rop a Mine                  */
#define Y0357 357                      /* I - <I>nformation about your ship  */
#define Y0358 358                      /* Q - <Q>uit the game                */
#define Y0359 359                      /* S - Display <S>ector               */
#define Y0360 360                      /* T - <T>eam Menu                    */
#define Y0361 361                      /* <Attack>                           */
#define Y0362 362                      /* You don't have any fighters!       */
#define Y0363 363                      /* Attack with how many fighters?     */
#define Y0364 364                      /* You only have%s!                   */
#define Y0365 365                      /* RADIO MESSAGE COMING IN!           */
#define Y0366 366                      /* This is the captain of the fighter */
#define Y0367 367                      /* WE WISH TO SURRENDER!!!            */
#define Y0368 368                      /* Will you accept our surrender? [Y]/*/
#define Y0369 369                      /* Whee fyte to the deeth hoo-man slym*/
#define Y0370 370                      /* We'll DIE before joining with a sly*/
#define Y0371 371                      /*  We join your forces!              */
#define Y0372 372                      /* %s fighters in sector%s surrendered*/
#define Y0373 373                      /* %s fighters surrendered!           */
#define Y0374 374                      /*  You lost%s fighter(s)             */
#define Y0375 375                      /*  You destroyed%s enemy fighters.   */
#define Y0376 376                      /* Fighters gone! Enemy attacking your*/
#define Y0377 377                      /* %s destroyed%s fighters belonging t*/
#define Y0378 378                      /* %s turns bonus for destroying%s Xan*/
#define Y0379 379                      /* Collect%s                          */
#define Y0380 380                      /* %s collected%s                     */
#define Y0381 381                      /* You defeated all the fighters and h*/
#define Y0382 382                      /* We don't accept no Bribes %s!      */
#define Y0383 383                      /* Scram %s, This planet is OURS!     */
#define Y0384 384                      /* We just want your miserable life %s*/
#define Y0385 385                      /* We MAY join up if you pay us enough*/
#define Y0386 386                      /* You have%s credits. How much do you*/
#define Y0387 387                      /* You insult us %s! Prepare to DIE!  */
#define Y0388 388                      /* Good Deal! We join up with you!    */
#define Y0389 389                      /* This is a desperate move! Your engi*/
#define Y0390 390                      /* to recharge! You also risk a melt d*/
#define Y0391 391                      /* [y/N] -=>                          */
#define Y0392 392                      /* <Drop/Take Fighters>               */
#define Y0393 393                      /* You can't leave fighters in the Uni*/
#define Y0394 394                      /* There are already fighters in this */
#define Y0395 395                      /* You have%s fighters available.     */
#define Y0396 396                      /* Defend this sector with how many?  */
#define Y0397 397                      /* You don't have that many!          */
#define Y0398 398                      /* Done.  You have%s fighters left.   */
#define Y0399 399                      /* You don't HAVE any!                */
#define Y0400 400                      /* The Union doesnt like the home 7 se*/
#define Y0401 401                      /* You have%s mines. Drop how many? [0*/
#define Y0402 402                      /* Sector%s is now mined!             */
#define Y0403 403                      /*  cruise missile                    */
#define Y0404 404                      /*  plasma bolt                       */
#define Y0405 405                      /* You dont have any!                 */
#define Y0406 406                      /* You have%s. Send your%sto what sect*/
#define Y0407 407                      /* Invalid Sector number!             */
#define Y0408 408                      /* Send how many? [0] ?               */
#define Y0409 409                      /* You dont have that many!           */
#define Y0410 410                      /* NOT attacking team member %s!      */
#define Y0411 411                      /* Attack %s (Y/N)[Y]?                */
#define Y0412 412                      /* There's no one here!               */
#define Y0413 413                      /* You have%s. Use how many fighters? */
#define Y0414 414                      /* You lost%s fighter(s),%s remain.   */
#define Y0415 415                      /* You destroyed%s enemy fighters,%s r*/
#define Y0416 416                      /* Fighters eliminated! Attacking the */
#define Y0417 417                      /*   -  %s had sector mines! They EXPL*/
#define Y0418 418                      /* Commerce report for Earth: %s %s   */
#define Y0419 419                      /* ----------------------*--------*---*/
#define Y0420 420                      /*          ITEM         *  COST  * CA*/
#define Y0421 421                      /* [1] Cloak Energy                   */
#define Y0422 422                      /* *%s                                */
#define Y0423 423                      /* *%s                                */
#define Y0424 424                      /* [2] Cargo Holds                    */
#define Y0425 425                      /* [3] Fighters                       */
#define Y0426 426                      /* [4] Play Lottery                   */
#define Y0427 427                      /* * 5                                */
#define Y0428 428                      /* [5] Danger Scanner                 */
#define Y0429 429                      /* [6] Anti-Cloak Device              */
#define Y0430 430                      /* [7] Ground Forces                  */
#define Y0431 431                      /* [8] Shield Power                   */
#define Y0432 432                      /* [9] Hire Spies (Each)              */
#define Y0433 433                      /* This port is owned by:             */
#define Y0434 434                      /* YOU, Credits:%s                    */
#define Y0435 435                      /* Commerce report for %s: %s %s      */
#define Y0436 436                      /*  Items         Status      # units */
#define Y0437 437                      /*   Buying                           */
#define Y0438 438                      /*   Selling                          */
#define Y0439 439                      /*     %s                             */
#define Y0440 440                      /* No port here!                      */
#define Y0441 441                      /* Earth                              */
#define Y0442 442                      /* You already OWN this port %s!      */
#define Y0443 443                      /* This port is for sale for%s credits*/
#define Y0444 444                      /* Come back when you can afford it!  */
#define Y0445 445                      /* You may buy it from %s if you wish.*/
#define Y0446 446                      /* Do you wish to buy it? [y/N]       */
#define Y0447 447                      /* Sold!                              */
#define Y0448 448                      /* Credits transferred to %s's account*/
#define Y0449 449                      /* %s bought your port "%s" in%s for%s*/
#define Y0450 450                      /* Congratulations %s! When others tra*/
#define Y0451 451                      /* will go into the port treasury for */
#define Y0452 452                      /* This isn't your port!              */
#define Y0453 453                      /* Can't rename Earth!                */
#define Y0454 454                      /* <Port>                             */
#define Y0455 455                      /* Docking,                           */
#define Y0456 456                      /* We don't want your goods and you ca*/
#define Y0457 457                      /* You have%s credits and%s empty carg*/
#define Y0458 458                      /* [I] Ship Info -=*=- [0] Leave Port */
#define Y0459 459                      /* Credits:%s -=*=- Buy Which Item? -=*/
#define Y0460 460                      /* INAVLID CHOICE!                    */
#define Y0461 461                      /* You dont need any holds.           */
#define Y0462 462                      /* You need%s holds.                  */
#define Y0463 463                      /* Buy how many holds? [0]?           */
#define Y0464 464                      /* You don't need that many!          */
#define Y0465 465                      /* Buy how many fighters? [0]?        */
#define Y0466 466                      /* You can't afford a lottery ticket! */
#define Y0467 467                      /* Welcome to the Intergalactic Pick-6*/
#define Y0468 468                      /* Enter a 6 digit number for the lott*/
#define Y0469 469                      /* Cloak energy is down by%s%%.       */
#define Y0470 470                      /* Buy how many points of Cloak Energy*/
#define Y0471 471                      /* You can't have over 100%% cloak!   */
#define Y0472 472                      /* You already HAVE a Danger Scanner! */
#define Y0473 473                      /* You cannot afford a Danger Scanner!*/
#define Y0474 474                      /* Danger Scanner installed in your sh*/
#define Y0475 475                      /* Anti-Cloaking Device works for this*/
#define Y0476 476                      /* Hit [Enter]                        */
#define Y0477 477                      /* Buy how many ground force units? [0*/
#define Y0478 478                      /* Buy how much shield power? [0]?    */
#define Y0479 479                      /*  more                              */
#define Y0480 480                      /* You have%s spies active already.   */
#define Y0481 481                      /* Hire how many%s spies? [0]?        */
#define Y0482 482                      /* Max spies allowed is 3!            */
#define Y0483 483                      /* Start spy #%s in what sector?      */
#define Y0484 484                      /* You do not have enough credits!    */
#define Y0485 485                      /* sell                               */
#define Y0486 486                      /* We are %sing up to%s.  You have%s i*/
#define Y0487 487                      /* How many holds of                  */
#define Y0488 488                      /* Organics                           */
#define Y0489 489                      /* Equipment                          */
#define Y0490 490                      /* %s do you want to %s [%s ]?        */
#define Y0491 491                      /* don't have                         */
#define Y0492 492                      /* don't need                         */
#define Y0493 493                      /* We %s that much!                   */
#define Y0494 494                      /* You don't have enough cargo holds. */
#define Y0495 495                      /* can't afford                       */
#define Y0496 496                      /* You %s that much!                  */
#define Y0497 497                      /* We're not selling that many.       */
#define Y0498 498                      /* We don't want that many.           */
#define Y0499 499                      /* You don't have that much!          */
#define Y0500 500                      /* Agreed,%s units.                   */
#define Y0501 501                      /* We'll sell them for                */
#define Y0502 502                      /* We'll buy them for                 */
#define Y0503 503                      /* %s%s credits.                      */
#define Y0504 504                      /* Do you agree? [Y/n]                */
#define Y0505 505                      /* Never mind!                        */
#define Y0506 506                      /* We'll take them!                   */
#define Y0507 507                      /* It's Yours!                        */
#define Y0508 508                      /* This port is called: "%s".         */
#define Y0509 509                      /* Press [ENTER] to keep same name.   */
#define Y0510 510                      /* Please enter a NAME for your port. */
#define Y0511 511                      /* -=>                                */
#define Y0512 512                      /* "%s" Is this OK? [y/N]             */
#define Y0513 513                      /* Planet: %s                         */
#define Y0514 514                      /*  Item           Production     Amou*/
#define Y0515 515                      /* Moving planets costs 10 turns per s*/
#define Y0516 516                      /* Move planet to what sector?        */
#define Y0517 517                      /* Hey, look out the window dummy!    */
#define Y0518 518                      /* Valid sector numbers are from 1 to%*/
#define Y0519 519                      /* The shortest path from sector%s to */
#define Y0520 520                      /* Distance is%s and will take%s turns*/
#define Y0521 521                      /* Not enough turns left to move the p*/
#define Y0522 522                      /* You have%s turns left.             */
#define Y0523 523                      /* Move the planet? (Y/[N])           */
#define Y0524 524                      /* Planet thrusters engaged.          */
#define Y0525 525                      /* Moving to sector:                  */
#define Y0526 526                      /* Drop how many ground force units on*/
#define Y0527 527                      /* Insuficient forces!                */
#define Y0528 528                      /* Ground force strength now at%s unit*/
#define Y0529 529                      /* <Land/Create planet>               */
#define Y0530 530                      /* Sensors report ground forces of%s u*/
#define Y0531 531                      /* Do you wish to try to force a landi*/
#define Y0532 532                      /* There is no planet in this sector. */
#define Y0533 533                      /* You have%s credits.                */
#define Y0534 534                      /* Do you wish to buy a planet(Y/N) [N*/
#define Y0535 535                      /* Use how many ground forces? You hav*/
#define Y0536 536                      /* I'm sorry, but all planets are take*/
#define Y0537 537                      /*   -  %s made a planet: %s          */
#define Y0538 538                      /* Planet "%s" created with Genesis De*/
#define Y0539 539                      /* You have%s free cargo holds.       */
#define Y0540 540                      /* Time:%sPlanet command (?=help) [A]?*/
#define Y0541 541                      /* 1 - Take Ore                       */
#define Y0542 542                      /* 2 - Take Organics                  */
#define Y0543 543                      /* 3 - Take Equipment                 */
#define Y0544 544                      /* 4 - Take Fighters                  */
#define Y0545 545                      /* 5 - Take Missiles                  */
#define Y0546 546                      /* 6 - Take Mines                     */
#define Y0547 547                      /* 9 - Take Plasma Bolts              */
#define Y0548 548                      /* A - Take <A>ll (Default)           */
#define Y0549 549                      /* B - Planet's <B>ank                */
#define Y0550 550                      /* D - <D>isplay Planet               */
#define Y0551 551                      /* F - Take/Leave Ground <F>orces     */
#define Y0552 552                      /* L - <L>eave Planet                 */
#define Y0553 553                      /* N - Re-<N>ame Planet               */
#define Y0554 554                      /* T - <T>ransfer Cargo to Planet     */
#define Y0555 555                      /* ! - Use Planet Thrusters           */
#define Y0556 556                      /* $ - Raise Productivity             */
#define Y0557 557                      /* <Take                              */
#define Y0558 558                      /* Ore>                               */
#define Y0559 559                      /* Organics)                          */
#define Y0560 560                      /* Equipment)                         */
#define Y0561 561                      /* Fighters)                          */
#define Y0562 562                      /* Missiles)                          */
#define Y0563 563                      /* Mines)                             */
#define Y0564 564                      /* Plasma Bolts>                      */
#define Y0565 565                      /* How much [%s ]?                    */
#define Y0566 566                      /* You can't take that much!          */
#define Y0567 567                      /* <Take all>                         */
#define Y0568 568                      /* Taking:                            */
#define Y0569 569                      /* <Transfer items to planet>         */
#define Y0570 570                      /* Transfer which item?               */
#define Y0571 571                      /* [B] Plasma Bolts                   */
#define Y0572 572                      /* [C] Cargo                          */
#define Y0573 573                      /* [F] Fighters                       */
#define Y0574 574                      /* [S] Missiles                       */
#define Y0575 575                      /* [M] Mines                          */
#define Y0576 576                      /* -=>                                */
#define Y0577 577                      /* You don't have any cargo!          */
#define Y0578 578                      /* Cargo transferred!!                */
#define Y0579 579                      /* Plasma Bolts Transferred!          */
#define Y0580 580                      /* Missiles Transferred!              */
#define Y0581 581                      /* You have%s fighters. Transfer how m*/
#define Y0582 582                      /* Fighters Transferred!              */
#define Y0583 583                      /* Mines Transferred!                 */
#define Y0584 584                      /* Welcome to the intergalactic bank o*/
#define Y0585 585                      /* How many credits do you want in the*/
#define Y0586 586                      /* We are a SAVINGS not a LOAN institu*/
#define Y0587 587                      /* You don't have that many Credits!  */
#define Y0588 588                      /* You have%s credits on deposit at 1%*/
#define Y0589 589                      /* Have a nice day!                   */
#define Y0590 590                      /* Productivity is increased by 1 Unit*/
#define Y0591 591                      /* You have%s Credits.                */
#define Y0592 592                      /* Spend how much to raise productivit*/
#define Y0593 593                      /* You dont have that many credits!   */
#define Y0594 594                      /* Productivity increased by%s units o*/
#define Y0595 595                      /* Also increased: Fighters:%s        */
#define Y0596 596                      /* , Missiles:%s                      */
#define Y0597 597                      /* , Mines:%s                         */
#define Y0598 598                      /* , Plasma Bolts:%s                  */
#define Y0599 599                      /* You can't re-name this planet!     */
#define Y0600 600                      /* What do you want to name this plane*/
#define Y0601 601                      /* I Don't think so!                  */
#define Y0602 602                      /* "%s" Is this OK? (Y/n) [Y] ?       */
#define Y0603 603                      /* 1) Exit Team menu                  */
#define Y0604 604                      /* 2) Create a Team                   */
#define Y0605 605                      /* 3) Join a Team                     */
#define Y0606 606                      /* 4) Quit a Team                     */
#define Y0607 607                      /* 5) Search for Team Members & Resour*/
#define Y0608 608                      /* 6) Transfer Fighters to Defense For*/
#define Y0609 609                      /* 7) Banish a Team Member            */
#define Y0610 610                      /* 8) Change Team Password            */
#define Y0611 611                      /* 9) Change Team Name                */
#define Y0612 612                      /* Time:%sTeam Command?               */
#define Y0613 613                      /* Invalid Choice!                    */
#define Y0614 614                      /* Entering a New Team...             */
#define Y0615 615                      /* %s] %s                             */
#define Y0616 616                      /* Which team do you wish to join (0=q*/
#define Y0617 617                      /* Are you sure you wish to quit your */
#define Y0618 618                      /* Name                               */
#define Y0619 619                      /* ====================               */
#define Y0620 620                      /* Defending;                         */
#define Y0621 621                      /* Planets;                           */
#define Y0622 622                      /* None Found                         */
#define Y0623 623                      /* There IS no defense force here!    */
#define Y0624 624                      /* That team is dead!                 */
#define Y0625 625                      /* The Team you picked is full!!      */
#define Y0626 626                      /* Team #%s: %s                       */
#define Y0627 627                      /* Please enter Password to Join Team?*/
#define Y0628 628                      /* You have been removed from Team pla*/
#define Y0629 629                      /* You have%s fighters.               */
#define Y0630 630                      /* There are%s fighters here.         */
#define Y0631 631                      /* How many fighters do you wish to tr*/
#define Y0632 632                      /* Banish %s (Y/[N])?                 */
#define Y0633 633                      /* End of List                        */
#define Y0634 634                      /* %s Created Team%s -=- %s           */
#define Y0635 635                      /* Team number [%s ] [%s] CREATED!    */
#define Y0636 636                      /* Invalid Password entered!          */
#define Y0637 637                      /* %s Joined Team%s                   */
#define Y0638 638                      /* Your Team info has been recorded!  */
#define Y0639 639                      /* Fighters transferred!              */
#define Y0640 640                      /* Pick a name for your Team (41 chars*/
#define Y0641 641                      /* Team names MUST more than 2 letters*/
#define Y0642 642                      /* Please Pick a Password for your Tea*/
#define Y0643 643                      /* Password MUST be 4 characters!     */
#define Y0644 644                      /* REMEMBER YOUR TEAM PASSWORD SO OTHE*/
#define Y0645 645                      /* <Computer activated>               */
#define Y0646 646                      /*  Computer commands:                */
#define Y0647 647                      /*  1) Exit Computer                  */
#define Y0648 648                      /*  2) Port Report                    */
#define Y0649 649                      /*  3) Autopilot                      */
#define Y0650 650                      /*  4) Rank Teams & Players           */
#define Y0651 651                      /*  5) Send Radio Message             */
#define Y0652 652                      /*  6) Radio Message Log              */
#define Y0653 653                      /*  7) Set autopilot Sectors to Avoid */
#define Y0654 654                      /*  8) Galactic Newspaper             */
#define Y0655 655                      /*  9) Planet Report                  */
#define Y0656 656                      /* 10) Path Finder                    */
#define Y0657 657                      /* 11) Fighter Finder (Yours)         */
#define Y0658 658                      /* 12) Port(s) Treasury Report        */
#define Y0659 659                      /* 13) Planet Finder (Yours)          */
#define Y0660 660                      /* 14) Find Nearest Ports             */
#define Y0661 661                      /* 15) Show Active Spies              */
#define Y0662 662                      /* 16) Find Port Pairs                */
#define Y0663 663                      /* 17) Check Profits of Adjacent Ports*/
#define Y0664 664                      /* Time:%sComputer command (?=help)?  */
#define Y0665 665                      /* Show buying/selling [1] Equ, [2] Or*/
#define Y0666 666                      /* [Y] Your Ports, [T] Team's Ports, [*/
#define Y0667 667                      /* [U] Un-owned Ports OR [A] All Ports*/
#define Y0668 668                      /* You dont belong to a team!         */
#define Y0669 669                      /* You dont own any!                  */
#define Y0670 670                      /* Find ports [B] Buying or [S] Sellin*/
#define Y0671 671                      /* You may set the autopilot to avoid */
#define Y0672 672                      /* Current sectors to avoid are:      */
#define Y0673 673                      /* [%s ]  -=> %s                      */
#define Y0674 674                      /* Enter the number of the slot to cha*/
#define Y0675 675                      /* Enter the sector you wish to avoid */
#define Y0676 676                      /* Don't BREAK the 'ON' button!       */
#define Y0677 677                      /* Does not compute                   */
#define Y0678 678                      /* Sector%s                           */
#define Y0679 679                      /* Sector%s now locked out.           */
#define Y0680 680                      /* Sector%s now available.            */
#define Y0681 681                      /* Do you want to read [T]oday's or [Y*/
#define Y0682 682                      /* Enter sector number port is in -=> */
#define Y0683 683                      /* Invalid sector number! Range is 1 -*/
#define Y0684 684                      /* Enter start for path search?       */
#define Y0685 685                      /* What sector do you want to go to?  */
#define Y0686 686                      /* Course will take%s turns.          */
#define Y0687 687                      /* Not enough turns left to autopilot */
#define Y0688 688                      /* Enter course into autopilot? (Y/[N]*/
#define Y0689 689                      /* Autopilot Engaged.                 */
#define Y0690 690                      /* Enter 'O' to see OLD scoreboard or */
#define Y0691 691                      /* P l a y e r  R a n k i n g s       */
#define Y0692 692                      /* %s [Y]?                            */
#define Y0693 693                      /* What sector number is the planet in*/
#define Y0694 694                      /* Valid sector numbers are from 1 to%*/
#define Y0695 695                      /* Planet: %s -*- Ground Forces:%s    */
#define Y0696 696                      /* Searching;                         */
#define Y0697 697                      /*  Sector                            */
#define Y0698 698                      /* Amount                             */
#define Y0699 699                      /* --------*--------                  */
#define Y0700 700                      /*  NONE found!                       */
#define Y0701 701                      /* <Computer deactivated>             */
#define Y0702 702                      /* You do not have any spies!         */
#define Y0703 703                      /* Spy #%s will hunt in sector%s.     */
#define Y0704 704                      /* It has been written that one day a */
#define Y0705 705                      /* and wipe the universe clean of the */
#define Y0706 706                      /* Are you that Trader %s [y/N]       */
#define Y0707 707                      /* *FUNCTION DISABLED*                */
#define Y0708 708                      /* You are not up to the challenge. Yo*/
#define Y0709 709                      /* enough to initiate Genesis. You are*/
#define Y0710 710                      /* ...and so it was written, that one */
#define Y0711 711                      /* would wipe away the all of the evil*/
#define Y0712 712                      /* Do you want instructions (Y/N) [N]?*/
#define Y0713 713                      /* Warming up sub-space radio.        */
#define Y0714 714                      /* Send a message to who? (search stri*/
#define Y0715 715                      /* You Don't belong to a team!        */
#define Y0716 716                      /* This will be a broadcast message to*/
#define Y0717 717                      /* Tuning in to %s's frequency.       */
#define Y0718 718                      /*    Due to the distances involved, m*/
#define Y0719 719                      /* Message full!                      */
#define Y0720 720                      /* [L] List [S] Send [A] Abort [C] Con*/
#define Y0721 721                      /* Are you sure? [y/N]                */
#define Y0722 722                      /*   -  Message from: %s              */
#define Y0723 723                      /*   -  %s                            */
#define Y0724 724                      /* Transmission successful!           */
#define Y0725 725                      /* Edit Which line? (1 -%s) -=>       */
#define Y0726 726                      /* INVALID LINE NUMBER!               */
#define Y0727 727                      /* Line%s reads:                      */
#define Y0728 728                      /* "%s"                               */
#define Y0729 729                      /* Replace what section? -=>          */
#define Y0730 730                      /* "%s" NOT FOUND in line%s!          */
#define Y0731 731                      /* Replace it with what? -=>          */
#define Y0732 732                      /* Line%s now reads:                  */
#define Y0733 733                      /* Is this OK? [Y/N]? -=>             */
#define Y0734 734                      /* Change Saved!                      */
#define Y0735 735                      /* CANCELED!                          */
#define Y0736 736                      /* Cntl-X to Stop                     */
#define Y0737 737                      /* *** GAME FILE [%s] NOT FOUND! ***  */
#define Y0738 738                      /* Hi %s!  This is %s,                */
#define Y0739 739                      /* USER FELL ASLEEP!.                 */
#define Y0740 740                      /* ...TIME LIMIT EXCEEDED!...         */
#define Y0741 741                      /* Yankee Trader is in use on another */
#define Y0742 742                      /* Another ship is docked here.       */
#define Y0743 743                      /* Another ship is on the surface.    */
#define Y0744 744                      /* All team numbers are in use.       */
#define Y0745 745                      /* Course lost.                       */
#define Y0746 746                      /*   -  Xannor group%s lost its course*/
#define Y0747 747                      /* Version 3.6 * YT * Compiled 03/16/9*/
#define Y0748 748                      /* Ore..........                      */
#define Y0749 749                      /* Organics.....                      */
#define Y0750 750                      /* Equipment....                      */
#define Y0751 751                      /* Fighters.....                      */
#define Y0752 752                      /* Missiles.....                      */
#define Y0753 753                      /* Mines........                      */
#define Y0754 754                      /* Credits......                      */
#define Y0755 755                      /* Forces.......                      */
#define Y0756 756                      /* Plasma bolts.                      */
#define Y0757 757                      /* No information available.          */
#define Y0758 758                      /* Working.                           */
#define Y0759 759                      /* Not found.                         */
#define Y0760 760                      /* Sorry but you have no turns left.  */
#define Y0761 761                      /* Searching my records for your name.*/
#define Y0762 762                      /* Invalid command.                   */
#define Y0763 763                      /* any number between 2 and 20. Exampl*/
#define Y0764 764                      /* You can't get there from here.     */
#define Y0765 765                      /* Your Alias has been recorded. Have */
#define Y0766 766                      /* Alas, today is not the day that the*/
#define Y0767 767                      /* =============  ============   =====*/
#define Y0768 768                      /* Landing...                         */
#define Y0769 769                      /* Planets cost 25000 credits.        */
#define Y0770 770                      /* You're too poor to buy one.        */
#define Y0771 771                      /* One has to be destroyed before you */
#define Y0772 772                      /* To increase productivity on your ne*/
#define Y0773 773                      /* They don't have that many.         */
#define Y0774 774                      /* ----------------------*--------*---*/
#define Y0775 775                      /* =======       =========   =========*/
#define Y0776 776                      /* What a shame.. it's a nice port!   */
#define Y0777 777                      /* buy                                */
#define Y0778 778                      /* Ore                                */
#define Y0779 779                      /* You have to defeat the fighters bef*/
#define Y0780 780                      /* You don't have any fighters.       */
#define Y0781 781                      /* There are no other ships in this se*/
#define Y0782 782                      /* Locating Team Members, Planets & De*/
#define Y0783 783                      /* Done. Now change your Team Password*/
#define Y0784 784                      /* ** The Prophesy has been fulfilled */
#define Y0785 785                      /* NO YESTERDAY'S NEWS TO READ!       */
#define Y0786 786                      /* **********************             */
#define Y0787 787                      /* **                  **             */
#define Y0788 788                      /* ** Game Initialized **             */
#define Y0789 789                      /*  *** Cloaking Device Energy Expired*/
#define Y0790 790                      /* Your cloaking energy ran out at %s */
#define Y0791 791                      /*  *** %s deleted from game          */
#define Y0792 792                      /*  ***%s ports contracted the plague */
#define Y0793 793                      /*   -  %s has struck planet %s as a r*/
#define Y0794 794                      /* CIVIL WAR                          */
#define Y0795 795                      /* A PLAGUE                           */
#define Y0796 796                      /*   -  Productivity reduced from%s un*/
#define Y0797 797                      /*   -  Ground forces reduced from%s t*/
#define Y0798 798                      /*   - %s credits were spent putting d*/
#define Y0799 799                      /*   -  The Wanderer is missing or has*/
#define Y0800 800                      /*   -  The Wanderer regenerated with */
#define Y0801 801                      /*   -  The Xannor have made a Planet!*/
#define Y0802 802                      /* The Xannor home base now has a plan*/
#define Y0803 803                      /* *** Error - Sector path not found -*/
#define Y0804 804                      /* Ha! We kilt%s of yoor fyterz hoo-ma*/
#define Y0805 805                      /* Peh! Whee maik yoor wheak sheeldz%s*/
#define Y0806 806                      /*  *** %s: lost%s, dstrd%s           */
#define Y0807 807                      /*  (Xannor Lost) - Shields:%s        */
#define Y0808 808                      /*  (Player Killed)                   */
#define Y0809 809                      /* HA! We kilt yoo yoo hoo-man slyme b*/
#define Y0810 810                      /*  ***%s Xannor attacked the planet "*/
#define Y0811 811                      /*  *** Planet "%s"                   */
#define Y0812 812                      /*  *** Xannor fighters               */
#define Y0813 813                      /* %s destroyed!                      */
#define Y0814 814                      /*  ***%s Xannor hit sector mines in s*/
#define Y0815 815                      /*  *** The Xannor were killed!       */
#define Y0816 816                      /*  *** Lost a total of%s fighters!   */
#define Y0817 817                      /*  *** Mercenaries                   */
#define Y0818 818                      /* : lost%s, dstrd%s (                */
#define Y0819 819                      /* Plyr ftrs dstrd)                   */
#define Y0820 820                      /* Xannor ftrs dstrd)                 */
#define Y0821 821                      /* The Mercenaries                    */
#define Y0822 822                      /*  *** The Xannor are attempting to r*/
#define Y0823 823                      /*  *** Successful!                   */
#define Y0824 824                      /*  *** Failed!                       */
#define Y0825 825                      /*  *** The Xannor have MOVED their He*/
#define Y0826 826                      /*   -  Xannor report:                */
#define Y0827 827                      /* Calculated Dynamic Xannor Regenerat*/
#define Y0828 828                      /*  *** Xannor REVENGE! ***.          */
#define Y0829 829                      /*   -  The goverment has collected%s */
#define Y0830 830                      /*   -  The Mercenaries have built a h*/
#define Y0831 831                      /*   -  The government has hired%s mer*/
#define Y0832 832                      /*   - %s fighters in sector%s belongi*/
#define Y0833 833                      /*  ***%s mercenaries hit sector mines*/
#define Y0834 834                      /*  *** The mercenariers were killed! */
#define Y0835 835                      /*   - %s Mercenaries captured planet */
#define Y0836 836                      /*   - %s Mercenaries taking%s fighter*/
#define Y0837 837                      /* The Xannor                         */
#define Y0838 838                      /*  ***%s Mercenaries joined %s's Defe*/
#define Y0839 839                      /*  ***%s of our boys joined your defe*/
#define Y0840 840                      /*  ***%s Mercenaries attacking%s figh*/
#define Y0841 841                      /*  *** The Mercenaries %s            */
#define Y0842 842                      /* Won!                               */
#define Y0843 843                      /* Lost!                              */
#define Y0844 844                      /* %s's Planet                        */
#define Y0845 845                      /*  *** %s won a PLANET in the SUPER L*/
#define Y0846 846                      /* .You won a PLANET in the SUPER-LOTT*/
#define Y0847 847                      /* %s %s: Maintenance Program Ran %s  */
#define Y0848 848                      /*   -  Mercenary Report:             */
#define Y0849 849                      /* S%s                                */
#define Y0850 850                      /* B%s                                */
#define Y0851 851                      /*       %sK                          */
#define Y0852 852                      /* Equ                                */
#define Y0853 853                      /* Org                                */
#define Y0854 854                      /* All                                */
#define Y0855 855                      /* YOU                                */
#define Y0856 856                      /* s                                  */

#define YTMSGS 857

extern const CHAR *const yt_msgs[YTMSGS];

#endif                                 /* YTMSG_H                            */
