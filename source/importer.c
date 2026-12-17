#include "importer.h"
#include "assets.h"
#include "achievements.h"
#include "libraries.h"
#include "soundlib/spu_soundlib.h"
#include "soundlib/audioplayer.h"
#include "spu_soundmodule.bin.h"

char global_name[] = "PS3Sweeper+";
char global_version[] = "v0.6 Alpha";

int current_bgm = 1;
int desired_bgm = 1;

int smiley_face = 0;

bool konami_test = false;

bool doLogs = false;
bool ultrakill_dlc = false;

float ship_x = -40.0f;
float ship_y = -22.0f;
int ship_r = 0;
bool ship_a = false;

int route_selector = 0;

bool show_shit = false;
bool bad_apple_plays = false;
int saved_route = 0;
int global_route = 0;
int global_route_tex = 1;

int ranks_ep_1[8];
int ranks_ep_2[8];
int ranks_ep_3[8];
int ranks_ep_4[8];
int ranks_ep_5[8];
int ranks_ep_6[8];
int ranks_ep_7[8];

int rank_result = 0;
int ten_arena = 0;

bool easter_egg = false;

bool legacy_9_time = false;

bool button_x_hold = false;
bool button_start_hold = false;
bool paused = false;

int global_minecoins = 0;
int current_minecoins = 0;
int level_minecoins = 0;
float RENDER_SIZE;

float time_total = 0.0f;
float corruption = 0.0f;

int cursor_x = (876-40)/2;
int cursor_y = (560-22)/2;

float boss_render_x = 0.0f;

int RENDERING_PIXELS = 16;
float RENDERING_SIZE = 2.0f;
int FIRST_CLICK = 1;

int R_SENSITIVITY = 4;

int i_10 = 0;
int language = 0;

int mistakes = 0;
int local_mistakes = 0;

bool ep2_unlock = false;
bool ep3_unlock = false;
bool ep4_unlock = false;
bool ep5_unlock = false;
bool ep6_unlock = false;
bool ep7_unlock = false;

bool use_custom_sweeper = false;
bool use_camera_sweeper = false;
int custom_sweeper_size = 0;

float timer_seconds = 0;
int timer_running = 0;
float time_left = 0.0f;
bool time_decrease = false;

int screen_x = 0;

int screen_w = 848 / 2;
int screen_h = 512 / 2;

int offset_x;
int offset_y;
int ui_offset_y = 66;

int bad_apple = 0;
int temp_fp_music = 0;
int temp_fp_w = 0;
int temp_fp_h = 0;
int temp_fp_m = 0;

int setting_guarantee = 0;
bool shop_unlocked = 0;

bool playing_bgm = false;
bool custom_music = false;

bool has_custom_main = false;
bool has_custom_win  = false;

bool seen_nine = false;
bool seen_fnine = false;
bool seen_ten = false;
bool seen_nten = false;
bool seen_eleven = false;
bool seen_meleven = false;
bool seen_twelve = false;
bool seen_ktwelve = false;
bool seen_nan = false;
bool seen_q = false;

bool show_warning = false;
bool show_logo = false;

void SetupTimeSettings()
{
	for(int _t = 0; _t < MAXLVLTEST; _t++)
	{
		level_time[_t] = 99999.9f;
	}
}

logoFlag logoFlags[500];
void SetupLogoFlags()
{
	for(int f = 0; f < 500; f++)
	{
		logoFlags[f].x = 0;
		logoFlags[f].y = 0;
	}
}

int EPISODE = 1;
int EPISODEs = 1; //for showing off
int EPISODEl = 1; //for showing off
int LEVEL = 0;
int LEVELl = 0; //for showing off
int DIFFICULTY = 1;
int DIFFICULTYs = 1; //for showing off
int DIFFICULTYl = 1; //for showing off
int LIFES = 3;
int LIFESl = 3;

int the_bg = 0;

bool show_ach = false;
const char* cur_ach_name = "Test Name";

int game_loaded = 0;
int free_play = 0;
int draw_grid_outlines = 0;

int explode_time = 0;
int disable_control = 0;
int reveal_mode = 0;
int start_music = 0;
int game_init = 0;

bool master_mode = false;
bool master_modeS = false; // show off

int splash_count = 0;
bool shop_first = false;
bool first_playing = true;

int fps = 0;
static int frames = 0;
static u64 last_time = 0;

float menu_x = 0.0f;
int menu_pos = 0;
float ze_x = 0.0f;
float ze_y = 0.0f;

bool shop_unlock_0 = false;
bool shop_unlock_1 = false;
bool shop_unlock_2 = false;
bool shop_unlock_3 = false;
bool shop_unlock_4 = false;
bool shop_unlock_5 = false;

bool specialthanks = false;
bool boss_options = false;

bool route_touhou_unlocked = false;
bool route_weird_unlocked = false;
bool route_playstation_unlocked = false;

void CollectAchievement(int ach)
{
	// currently unused cuz needs re-working
	/*
	bool achieve = *AchDb[ach].achievement;
	if(!achieve)
	{
		*AchDb[ach].achievement = true;
		cur_ach_name = AchDb[ach].name;
		show_ach = true;
		PlaySFX(&sfx_trophy);
	}
	*/
}

float lerp(int x, int y, float amount)
{
	return x + amount * (y - x);
}

float flerp(float x, float y, float amount)
{
	return x + amount * (y - x);
}

void UpdateFPS()
{
    u64 now = sysGetSystemTime();
    frames++;

    if(now - last_time >= 1000000ULL)
    {
        fps = frames;
        frames = 0;
        last_time = now;
    }
}

void creditsInit()
{
	credits[0] = "Jorel Simpson";
	credits[1] = "Axelbastian";
	credits[2] = "StrF1re";
	credits[3] = "bucanero";
	credits[4] = "Pren3k";
	credits[5] = "LokiThePlug";
	credits[6] = "EnergyPumpkin";
	credits[7] = "Team Shanghai Alice";
	credits[8] = "Alien Captain's Creator";
	credits[9] = "Cynthia";
	credits[10] = "PSL1GHT";
	credits[11] = "TOCHARA";
	credits[12] = "tiptopik";
	credits[13] = "Kirill9ka";
	credits[14] = "MirrorGuy";
	credits[15] = "artmet17";
	credits[16] = "Giga-T";
	credits[17] = "GemThe14";
	credits[18] = "Twelv";
	credits[19] = "Affocoder";
	credits[20] = "Jack Heredia";
	credits[21] = "S1lverC1ock2763";
	credits[22] = "1tsLek";
	credits[23] = "Creeper7925";
	credits[24] = "D_Fund3781";
	credits[25] = "UserAlex";
}

void SplashesInit()
{
	splash_count = 0;
	int bad_apple_dlc_installed = 0;
	
	splashes_random[0] = "Unused Splash?";
	splashes_random[splash_count++] = "Sweeping on PS3!";
	splashes_random[splash_count++] = "This is NOT a port!";
	splashes_random[splash_count++] = "Does not require PS Eye! It's optional!";
	splashes_random[splash_count++] = "April fools joke was peak";
	splashes_random[splash_count++] = "Contains touhouslop";
	splashes_random[splash_count++] = "Why so serious?";
	splashes_random[splash_count++] = "Keyboard is real?";
	splashes_random[splash_count++] = "Join AcidPS3DEV Discord Server!";
	splashes_random[splash_count++] = "Play the original game first!";
	splashes_random[splash_count++] = "Also play yawn's minesweeper";
	splashes_random[splash_count++] = "Also play Minesweeper Plus Plus";
	splashes_random[splash_count++] = "Also play Minesweeper Minus";
	splashes_random[splash_count++] = "Also play Minesweeper Plus: Second Destination";
	splashes_random[splash_count++] = "Also play Minesweeper Plus: Alien Captain Edition";
	splashes_random[splash_count++] = "Also play Minesweeper Times (if it comes out, hopefully)";
	splashes_random[splash_count++] = "Also play LandMinesweeper Plus";
	splashes_random[splash_count++] = "Also play Minesweeper Plus: Hard Mode";
	splashes_random[splash_count++] = "Also play Minesweeper Chronicles (if it gets hopefully finished)";
	splashes_random[splash_count++] = "Also play Minesweeper Plus on Roblox";
	splashes_random[splash_count++] = "Also play PolySweep (if it comes out)";
	splashes_random[splash_count++] = "Also play Minesweeper Plus: Deluxe (if it comes out)";
	splashes_random[splash_count++] = "Also play Minesweeper Plus: Community Edition";
	splashes_random[splash_count++] = "Also play Minesweeper Oddysey (if it comes out)";
	splashes_random[splash_count++] = "Also play Minesweeper Plus: Epilogue";
	splashes_random[splash_count++] = "Also play Minesweeper Plus: Silver's Custom Adventure";
	splashes_random[splash_count++] = "Also play Minesweeper Deluxe (if it comes out)";
	splashes_random[splash_count++] = "Also play.. are there any more MS+ fangames/mods out there?";
	splashes_random[splash_count++] = "Also play Hero's Advent";
	splashes_random[splash_count++] = "The MORSHU.";
	splashes_random[splash_count++] = "Why it was rewritten?";
	splashes_random[splash_count++] = "Better, than Minesweeper Plus: PS3 Edition";
	splashes_random[splash_count++] = "AI-Assisted code, because I suck at C.";
	splashes_random[splash_count++] = "Optimizing is at it's peakest.";
	splashes_random[splash_count++] = "idk about you but idk how to do baldi properly";
	splashes_random[splash_count++] = "CELL Programming";
	splashes_random[splash_count++] = "Yellow light of Death";
	splashes_random[splash_count++] = "REALITY SYNTHESIZER";
	//splashes_random[splash_count++] = "NEC-Tokens included!";
	splashes_random[splash_count++] = "I really suck at PS3 games coding.";
	splashes_random[splash_count++] = "aPS3e's alpha channel broken";
	splashes_random[splash_count++] = "Finally no freezes in emulators!";
	splashes_random[splash_count++] = "The definition of Insanity.";
	splashes_random[splash_count++] = "up up down down left right left right circle cross start.\n     oh wait, it doesnt work";
	splashes_random[splash_count++] = "why do i stay all night for this";
	splashes_random[splash_count++] = "I tried making MS+ for PS1 one time. It is pretty ok..";
	splashes_random[splash_count++] = "48x36 boards DO NOT GIVE YOU FRAMEDROPS!!!!!!!";
	splashes_random[splash_count++] = "Now with Full Episode 2!";
	splashes_random[splash_count++] = "Now with Full Episode 3..?";
	splashes_random[splash_count++] = "Minesweeper Plus on Java phones? Heh. Don't make me laugh.";
	splashes_random[splash_count++] = "DoodleBob plays his game on PS3. Neat.";
	splashes_random[splash_count++] = "The great fraction of time definition is... i forgor";
	splashes_random[splash_count++] = "man why everyone focused on bruhsweeper delta -_-";
	splashes_random[splash_count++] = "Привет, Россия!";
	splashes_random[splash_count++] = "Сәлем, Қазақстан!";
	splashes_random[splash_count++] = "01010000 01010011 00110011 !!!";
	splashes_random[splash_count++] = "211208 :>";
	splashes_random[splash_count++] = "Touhou mentioned";
	splashes_random[splash_count++] = "True PS3 Gaming B)";
	splashes_random[splash_count++] = "Bruhsweeper Delta is getting attention again:sob:";
	splashes_random[splash_count++] = "Don't let your dreams be dreams!";
	splashes_random[splash_count++] = "Stay safe, folks!";
	splashes_random[splash_count++] = "High Definition B)";
	splashes_random[splash_count++] = "Ask Jorel to get the PS3 ;)";
	splashes_random[splash_count++] = "MOM GET THE CAMERA";
	splashes_random[splash_count++] = "Share with your friends! The more, the merrier!";
	splashes_random[splash_count++] = "WELCOME TO THE AMAZING DIGITAL CREATION OF HATRED wait wha-";
	splashes_random[splash_count++] = "BRING BACK FLANDREKIDD";
	splashes_random[splash_count++] = "JACK BEATED THE OG 3 EPISODES WITH EVERY M RANK";
	splashes_random[splash_count++] = "I dare anyone complete Expert 10 without dying";
	splashes_random[splash_count++] = "Sweepers gonna sweep";
	splashes_random[splash_count++] = "Don't forget to feed me with a spoon!";
	splashes_random[splash_count++] = "Cutscenes?";
	splashes_random[splash_count++] = "BUGS. I HATE BUGS!!!!";
	splashes_random[splash_count++] = "Hate Lesbian Space Princess. Love PS3Sweeper+.";
	splashes_random[splash_count++] = "Ay, mate! Don't get snowgraved, heh!";
	splashes_random[splash_count++] = "Frozen Nine is not related to Deltarune.";
	splashes_random[splash_count++] = "Frozen Nine is related to Touhou Project instead.";
	splashes_random[splash_count++] = "He's gonna take you back to the past.";
	splashes_random[splash_count++] = "Does not contain too much if else stuff!";
	splashes_random[splash_count++] = "He he, GTA VI";
	splashes_random[splash_count++] = "One of the First PS3 games that support Kazakh Language!";
	splashes_random[splash_count++] = "NaN is coming...";
	splashes_random[splash_count++] = "TRUST THE PROCESS!";
	splashes_random[splash_count++] = "We need more language support!";
	splashes_random[splash_count++] = "Haters gonna hate, sweepers gonna sweep.";
	splashes_random[splash_count++] = "We're no strangers to love...";
	splashes_random[splash_count++] = "You know the rules and so do I.";
	splashes_random[splash_count++] = "Я держу тебя за руку и все расплывается";
	splashes_random[splash_count++] = "Shoutout to my best friends Kirill9ka, tiptopik & StrF1re!";
	splashes_random[splash_count++] = "КОЙШАМОБИЛЬ";
	splashes_random[splash_count++] = "You clearly don't own a Koishi Fumo.";
	splashes_random[splash_count++] = "OOOOEEEEOOOO I LOOK JUST LIKE BUDDY HOLLY";
	splashes_random[splash_count++] = "So many souls to play with, so little time...";
	splashes_random[splash_count++] = "Imagine this: you are minesweeping as Ristar";
	splashes_random[splash_count++] = "GRAND DAD????";
	splashes_random[splash_count++] = "Real name is MS+: PS3 Edition Re-built (MS+PS3ERB)";
	splashes_random[splash_count++] = "Now with boss combos!";
	splashes_random[splash_count++] = "Say NO to \"i use arch btw\" types of people";
	splashes_random[splash_count++] = "boom boom boom boom i want you in my room";
	splashes_random[splash_count++] = "boom boom boom i cant stop singing this bloody tune tune tune";
	splashes_random[splash_count++] = "And MS+PSP is Dead.";
	splashes_random[splash_count++] = "88005553535";
	splashes_random[splash_count++] = "That's not... the... ThornRing, is it...?";
	splashes_random[splash_count++] = "Lurk more, it's never enough.";
	splashes_random[splash_count++] = "Almost half-way through!";
	splashes_random[splash_count++] = "Things can go in weird way. Note that!";
	splashes_random[splash_count++] = "I do not like when my used content is not credited.";
	splashes_random[splash_count++] = "Holy cow, Second destination is out!";
	splashes_random[splash_count++] = "Why Hard mode references me so much lol";
	splashes_random[splash_count++] = "AJMonster618, please send me MSx v0.1 via email :)";
	splashes_random[splash_count++] = "Original game by Jorel Simpson, PS3 ver made by AcidNT3.1";
	splashes_random[splash_count++] = "GENERAL SWEEPY BEATED THE OG 3 EPISODES WITH EVERY M RANK\n      ON MOBILE!!";
	splashes_random[splash_count++] = "im having an emotional breakdown again";
	splashes_random[splash_count++] = "Achievements? When trophies support? :T";
	splashes_random[splash_count++] = "No tiny3d now. It's now better :)";
	splashes_random[splash_count++] = "eh, 10 is easy. i shall do something about it.";
	splashes_random[splash_count++] = "Make Yourself as a captain with PS Eye support!";
	splashes_random[splash_count++] = "yo i like that new logo animation";
	splashes_random[splash_count++] = "Actual .mp4 (specific) video support.";
	splashes_random[splash_count++] = "Now open-sourced!";
	splashes_random[splash_count++] = "when the";
	splashes_random[splash_count++] = "press l1+r1+l3+r3 to turn off ps3";
	
	FILE *za = fopen("/dev_hdd0/game/ACIDSTORE/USRDIR/EBOOT.BIN", "rb");
	if(za!=NULL)
	{
		splashes_random[splash_count++] = "Thanks for installing AcidPS3 Store! :D";
		splashes_random[splash_count++] = "Wow dude you have AcidPS3 Store installed? :)";
		splashes_random[splash_count++] = "Hello, fellow AcidPS3 Store user. Nice to see you here :>";
		splashes_random[splash_count++] = "Migrated from Github links to Archive.org!";
		fclose(za);
	}
	
	FILE *z1 = fopen("/dev_hdd0/game/MINESWEEP/USRDIR/dlc00/data.dat", "rb");
	FILE *z2 = fopen("/dev_hdd0/game/MINESWEEP/USRDIR/dlc00/mus.mp3", "rb");
	
	if(z1!=NULL)
	{
		bad_apple_dlc_installed++;
		fclose(z1);
	}
	if(z2!=NULL)
	{
		bad_apple_dlc_installed++;
		fclose(z2);
	}
	
	if(bad_apple_dlc_installed==2)
	{
		splashes_random[splash_count++] = "Nagareteku toki no naka de demo kedarusa ga hora guru guru mowaate\nwatashi kara hanareru kokoro mo mienai waa soo shiranai\ndo you even read this?";
		splashes_random[splash_count++] = "Bad Apple!! DLC Initialized!";
		splashes_random[splash_count++] = "I am a Bad Apple!! addict.";
		splashes_random[splash_count++] = "BAD APPLE!! SLOP";
		splashes_random[splash_count++] = "THE. BAD. APPLE. !!.";
		DebugLog("Bad Apple!! DLC Init!\n");
	}
	else if(bad_apple_dlc_installed==1)
	{
		splashes_random[splash_count++] = "Bad Apple!! DLC not installed correctly.";
		splashes_random[splash_count++] = "Please re-install Bad Apple!! DLC";
		DebugLog("Bad Apple!! DLC Init fail.\n");
	}
	
	splashes_random[splash_count] = "Somebody once told me the world is gonna roll me.";
};

int SplashesCount()
{
	return splash_count;
}

int sex = 2147483647;

void init_bgm()
{
	for(int z = 0; z < BGM_LIST; z++)
	{
		bgm[z] = "";
		bgm_start[z] = 0;
		bgm_end[z] = sex;
	}
	
	bgm[0] = MUS_DIR "title.mp3";
	bgm_start[0] = 18400;
	bgm_end[0] = 132794;
	
	bgm[1] = MUS_DIR "bgm1.mp3";
	bgm_start[1] = 499;
	bgm_end[1] = 45281;
	
	bgm[2] = MUS_DIR "bgm2.mp3";
	bgm_start[2] = 7801;
	bgm_end[2] = 54617;
	
	bgm[3] = MUS_DIR "bgm3.mp3";
	bgm[4] = MUS_DIR "bgm4.mp3";
	bgm_start[4] = 1782;
	bgm_end[4] = 137481;
	
	bgm[5] = MUS_DIR "bgm5.mp3";
	bgm[6] = MUS_DIR "bgm6.mp3";
	bgm_start[6] = 13439;
	bgm_end[6] = 69080;
	
	bgm[7] = MUS_DIR "bgm7.mp3";
	bgm[8] = MUS_DIR "bgm8.mp3";
	bgm_start[8] = 6548;
	bgm_end[8] = 104708-10;
	
	bgm[9] = MUS_DIR "ocean.mp3";
	bgm[10] = MUS_DIR "boss9_intro.mp3";
	bgm_start[10] = 29632;
	bgm_end[10] = 33763;
	
	bgm[11] = MUS_DIR "boss9.mp3";
	bgm_start[11] = 10995;
	bgm_end[11] = 100527;
	
	bgm[12] = MUS_DIR "boss10_intro.mp3";
	bgm_start[12] = 23725;
	bgm_end[12] = 26893;
	
	bgm[13] = MUS_DIR "boss10.mp3";
	bgm[14] = MUS_DIR "boss11_2.mp3";
	bgm[15] = MUS_DIR "boss11_intro.mp3";
	bgm_start[15] = 42881;
	bgm_end[15] = 70250-10;
	
	bgm[16] = MUS_DIR "boss11.mp3";
	bgm_start[16] = 3438;
	bgm_end[16] = 127540-10;
	
	bgm[17] = MUS_DIR "bgmrs.ogg";
	bgm_start[17] = 44300;
	bgm_end[17] = 103380;
	
	bgm[18] = MUS_DIR "bgms3m.ogg";
	bgm_start[18] = 44300;
	bgm_end[18] = 103380;
	
	bgm[19] = MUS_DIR "boss12_intro.ogg";
	bgm_start[19] = 23283;
	bgm_end[19] = 35027-10;
	
	bgm[20] = MUS_DIR "boss12.ogg";
	bgm[21] = MUS_DIR "boss12_2.ogg";
	
	bgm[22] = MUS_DIR "bossnan_intro.ogg";
	bgm_start[22] = 36566;
	bgm_end[22] = 54835;
	
	bgm[23] = MUS_DIR "bossnan.ogg";
	bgm_start[23] = 16805;
	bgm_end[23] = 202583;
	
	bgm[24] = MUS_DIR "dualshock_intro.ogg";
	bgm_start[24] = 36570;
	bgm_end[24] = 54830;
	
	bgm[25] = MUS_DIR "dualshock.ogg";
	
	// 26 and 27 are reserved
	// 28 is too, apparently.
	
	bgm[29] = MUS_DIR "boss_syscon_intro.ogg";
	bgm_start[29] = 46280;
	bgm_end[29] = 60000;
	bgm[30] = MUS_DIR "boss_syscon.ogg";
	
	bgm[51] = MUS_DIR "Ags1.mp3";
	bgm[52] = MUS_DIR "Ags2.mp3";
	bgm[53] = MUS_DIR "Ags3.mp3";
	bgm[54] = MUS_DIR "Ags4.mp3";
	
	bgm[55] = MUS_DIR "Ags5.mp3";
	bgm[56] = MUS_DIR "Ags6.mp3";
	bgm[57] = MUS_DIR "Ags7.mp3";
	bgm[58] = MUS_DIR "Ags8.mp3";
	
	bgm[59] = MUS_DIR "Ags9.mp3";
	bgm[60] = MUS_DIR "Ags10.mp3";
	bgm[61] = MUS_DIR "Ags11.mp3";
	
	bgm[62] = MUS_DIR "Agsrs.ogg";
	bgm[63] = MUS_DIR "Agss3m.ogg";
	bgm[64] = MUS_DIR "Ags12.ogg";
	
	bgm[68] = MUS_DIR "AgsNaN.ogg";
	
	// 99 - custom music
	// 100 - bad apple!!
	
	bgm[101] = MUS_DIR "win1.mp3";
	bgm[102] = MUS_DIR "win2.mp3";
	bgm[103] = MUS_DIR "win3.mp3";
	bgm[104] = MUS_DIR "win4.mp3";
	
	bgm[105] = MUS_DIR "win5.ogg";
	bgm[106] = MUS_DIR "win6.ogg";
	bgm[107] = MUS_DIR "win7.ogg";
	bgm[108] = MUS_DIR "win8.ogg";
	
	bgm[109] = MUS_DIR "boss9_win.ogg";
	bgm[110] = MUS_DIR "boss10_win.ogg";
	bgm[111] = MUS_DIR "boss11_win.ogg";
	bgm[112] = MUS_DIR "boss12_win.ogg";
	
	bgm[117] = MUS_DIR "winrs.ogg";
	bgm[118] = MUS_DIR "wins3m.ogg";
	bgm[119] = MUS_DIR "bossnan_win.ogg";
	
	bgm[123] = MUS_DIR "boss_syscon_win.ogg";
	
	bgm[151] = MUS_DIR "ls1.mp3";
	bgm[152] = MUS_DIR "ls2.mp3";
	bgm[153] = MUS_DIR "ls3.mp3";
	bgm[154] = MUS_DIR "ls4.mp3";
	
	bgm[155] = MUS_DIR "ls5.mp3";
	bgm[156] = MUS_DIR "ls6.mp3";
	bgm[157] = MUS_DIR "ls7.mp3";
	bgm[158] = MUS_DIR "ls8.mp3";
	
	bgm[159] = MUS_DIR "ls9.mp3";
	bgm[160] = MUS_DIR "ls10.mp3";
	bgm[161] = MUS_DIR "ls11.mp3";
	
	bgm[162] = MUS_DIR "lsrs.ogg";
	bgm[163] = MUS_DIR "lss3m.ogg";
	bgm[164] = MUS_DIR "ls12.ogg";
	
	bgm[168] = MUS_DIR "lsNaN.ogg";
	
	// 169 and 170 are reserved
	// 171 is too, apparently.
	bgm[172] = MUS_DIR "lsSYS.ogg";
	
	bgm[181] = MUS_DIR "weird/weirdroute.mp3";
	bgm[182] = MUS_DIR "weird/weirdroute2.mp3";
	bgm[183] = MUS_DIR "weird/weirdroute3.mp3";
	bgm[184] = MUS_DIR "weird/weirdroute4.mp3";
	bgm[185] = MUS_DIR "weird/weirdroute5.mp3";
	bgm[186] = MUS_DIR "weird/weirdroute6.mp3";
	bgm[187] = MUS_DIR "weird/weirdroute7.mp3";
	
	bgm[189] = MUS_DIR "bugged_ending.ogg";
	bgm[190] = MUS_DIR "wind.ogg";
	bgm[191] = MUS_DIR "untitled.ogg";
	bgm[192] = MUS_DIR "credits.ogg";
	bgm[193] = MUS_DIR "ending.ogg";
	bgm[194] = MUS_DIR "fourofakind_intro.ogg";
	
	bgm[195] = MUS_DIR "fourofakind.ogg";
	bgm_start[195] = 7997;
	bgm_end[195] = 88000;
	
	bgm[196] = MUS_DIR "fourofakind_win.ogg";
	
	bgm[197] = MUS_DIR "shop.ogg";
	bgm[198] = MUS_DIR "logo.ogg";
	// 199 - custom win music
	
	// Touhou route shit
	bgm[200] = MUS_DIR "title.mp3";
	bgm_start[200] = 18400;
	bgm_end[200] = 132794;
	
	bgm[201] = MUS_DIR "touhou/bgm1.ogg";
	bgm_start[201] = 18849;
	bgm_end[201] = 87395;
	
	bgm[202] = MUS_DIR "touhou/bgm2.ogg";
	bgm_start[202] = 414;
	bgm_end[202] = 139373;
	
	bgm[203] = MUS_DIR "touhou/bgm3.ogg";
	bgm_start[203] = 775;
	bgm_end[203] = 75084;
	
	bgm[204] = MUS_DIR "touhou/bgm4.ogg";
	bgm_start[204] = 25600;
	bgm_end[204] = 115160;
	
	bgm[205] = MUS_DIR "touhou/bgm5.ogg";
	bgm_start[205] = 17504;
	bgm_end[205] = 88304;
	
	// bgm[206] = MUS_DIR "touhou/bgm6.ogg";
	// bgm[207] = MUS_DIR "touhou/bgm7.ogg";
	bgm[208] = MUS_DIR "touhou/bgm8.ogg";
	
	// what the fuck
	// bgm[209] = MUS_DIR "touhou/boss9_2.ogg";
	// bgm_start[209] = 23337;
	// bgm_end[209] = 68479;
	
	bgm[210] = MUS_DIR "touhou/boss9_intro.ogg";
	bgm_start[210] = 29632;
	bgm_end[210] = 33763;
	
	bgm[211] = MUS_DIR "touhou/boss9.ogg";
	bgm_start[211] = 14172;
	bgm_end[211] = 129339;
	
	bgm[212] = MUS_DIR "touhou/boss10_intro.ogg";
	bgm_start[212] = 23725;
	bgm_end[212] = 26893;
	
	bgm[213] = MUS_DIR "touhou/boss10.ogg";
	bgm[214] = MUS_DIR "touhou/boss11_2.ogg";
	bgm[215] = MUS_DIR "touhou/boss11_intro.ogg";
	bgm_start[215] = 42881;
	bgm_end[215] = 70250-10;
	
	bgm[216] = MUS_DIR "touhou/boss11.ogg";
	bgm_start[216] = 3438;
	bgm_end[216] = 145504;
	
	bgm[219] = MUS_DIR "touhou/boss12_intro.ogg";
	bgm_start[219] = 23283;
	bgm_end[219] = 35027-10;
	
	bgm[220] = MUS_DIR "touhou/boss12.ogg";
	bgm[221] = MUS_DIR "touhou/boss12_2.ogg";
	
	bgm[222] = MUS_DIR "touhou/bossQ_intro.ogg";
	bgm[223] = MUS_DIR "touhou/bossQ.ogg";
	bgm_start[223] = 15219;
	bgm_end[223] = 143201;
	
	bgm[224] = MUS_DIR "touhou/dualshock_intro.ogg";
	bgm_start[224] = 36570;
	bgm_end[224] = 54830;
	
	bgm[225] = MUS_DIR "touhou/dualshock.ogg";
	
	bgm[251] = MUS_DIR "touhou/Ags1.ogg";
	bgm[252] = MUS_DIR "touhou/Ags2.ogg";
	bgm[253] = MUS_DIR "touhou/Ags3.ogg";
	bgm[254] = MUS_DIR "touhou/Ags4.ogg";
	bgm[255] = MUS_DIR "touhou/Ags5.ogg";
	// bgm[256] = MUS_DIR "touhou/Ags6.ogg";
	// bgm[257] = MUS_DIR "touhou/Ags7.ogg";
	bgm[258] = MUS_DIR "touhou/Ags8.ogg";
	bgm[259] = MUS_DIR "touhou/Ags9.ogg";
	bgm[260] = MUS_DIR "touhou/Ags10.ogg";
	bgm[261] = MUS_DIR "touhou/Ags11.ogg";
	
	bgm[264] = MUS_DIR "touhou/Ags12.ogg";
	
	bgm[268] = MUS_DIR "touhou/AgsQ.ogg";
	
	bgm[309] = MUS_DIR "touhou/boss9_win.ogg";
	bgm[310] = MUS_DIR "touhou/boss10_win.ogg";
	bgm[311] = MUS_DIR "touhou/boss11_win.ogg";
	bgm[312] = MUS_DIR "touhou/boss12_win.ogg";
	
	bgm[319] = MUS_DIR "touhou/bossQ_win.ogg";
	
	bgm[351] = MUS_DIR "touhou/ls1.ogg";
	bgm[352] = MUS_DIR "touhou/ls2.ogg";
	bgm[353] = MUS_DIR "touhou/ls3.ogg";
	bgm[354] = MUS_DIR "touhou/ls4.ogg";
	bgm[355] = MUS_DIR "touhou/ls5.ogg";
	// bgm[356] = MUS_DIR "touhou/ls6.ogg";
	// bgm[357] = MUS_DIR "touhou/ls7.ogg";
	bgm[358] = MUS_DIR "touhou/ls8.ogg";
	bgm[359] = MUS_DIR "touhou/ls9.ogg";
	bgm[360] = MUS_DIR "touhou/ls10.ogg";
	bgm[361] = MUS_DIR "touhou/ls11.ogg";
	
	bgm[364] = MUS_DIR "touhou/ls12.ogg";
	
	bgm[368] = MUS_DIR "touhou/lsQ.ogg";
	
	// coming soon 0_0
	bgm[400] = MUS_DIR "gb/title.ogg";
	bgm_start[400] = 18400;
	bgm_end[400] = 132794;
	
	bgm[401] = MUS_DIR "gb/bgm1.mp3";
	bgm_start[401] = 499;
	bgm_end[1] = 45281;
	
	bgm[402] = MUS_DIR "gb/bgm2.ogg";
	bgm_start[402] = 7801;
	bgm_end[402] = 54617;
	
	bgm[403] = MUS_DIR "gb/bgm3.mp3";
	// bgm[404] = MUS_DIR "gb/bgm4.ogg";
	// bgm_start[404] = 1782;
	// bgm_end[404] = 137481;
	
	bgm[405] = MUS_DIR "gb/bgm5.ogg";
	
	bgm[419] = MUS_DIR "gb/boss12_intro.ogg";
	bgm_start[419] = 23283;
	bgm_end[419] = 35027-10;
	
	bgm[420] = MUS_DIR "gb/boss12.ogg";
	bgm[421] = MUS_DIR "gb/boss12_2.ogg";
	
	bgm[422] = MUS_DIR "gb/bossnan_intro.ogg";
	bgm_start[422] = 36566;
	bgm_end[422] = 54835;
	
	bgm[423] = MUS_DIR "gb/bossnan.ogg";
	bgm_start[423] = 16805;
	bgm_end[423] = 202583;
	
	bgm[451] = MUS_DIR "gb/Ags1.mp3";
	bgm[452] = MUS_DIR "gb/Ags2.ogg";
	bgm[453] = MUS_DIR "gb/Ags3.mp3";
	//bgm[454] = MUS_DIR "gb/Ags4.ogg";
	
	bgm[455] = MUS_DIR "gb/Ags5.ogg";
	bgm[464] = MUS_DIR "gb/Ags12.ogg";
	
	bgm[468] = MUS_DIR "gb/AgsNaN.ogg";
	
	bgm[501] = MUS_DIR "gb/win1.mp3";
	bgm[502] = MUS_DIR "gb/win2.ogg";
	bgm[503] = MUS_DIR "gb/win3.mp3";
	//bgm[504] = MUS_DIR "gb/win4.ogg";
	
	bgm[505] = MUS_DIR "gb/win5.ogg";
	bgm[512] = MUS_DIR "touhou/boss12_win.ogg";
	
	bgm[519] = MUS_DIR "gb/bossnan_win.ogg";
	
	bgm[551] = MUS_DIR "gb/ls1.mp3";
	bgm[552] = MUS_DIR "gb/ls2.ogg";
	bgm[553] = MUS_DIR "gb/ls3.mp3";
	//bgm[554] = MUS_DIR "gb/ls4.ogg";
	
	bgm[555] = MUS_DIR "gb/ls5.ogg";
	bgm[564] = MUS_DIR "gb/ls12.ogg";
	bgm[593] = MUS_DIR "gb/ending.ogg";
	
	// weird route lmao
	// bgm[600] = MUS_DIR "weird/title.mp3";
	// bgm_start[600] = 18400;
	// bgm_end[600] = 132794;
	
	bgm[601] = MUS_DIR "weird/bgm_1.mp3";
	bgm[602] = MUS_DIR "weird/bgm_2.mp3";
	
	bgm[603] = MUS_DIR "weird/bgm_3.mp3";
	bgm_start[603] = 20570;
	bgm_end[603] = 185115;
	
	bgm[604] = MUS_DIR "weird/bgm_4.mp3";
	bgm[605] = MUS_DIR "weird/bgm_5.mp3";
	
	bgm[606] = MUS_DIR "weird/bgm_6.mp3"; // same structure ig
	bgm_start[606] = 13439;
	bgm_end[606] = 69080;
	
	bgm[607] = MUS_DIR "weird/bgm_7.mp3";
	bgm_start[607] = 750;
	bgm_end[607] = 115461;
	
	bgm[608] = MUS_DIR "weird/bgm_8.mp3";
	
	bgm[609] = MUS_DIR "weird/ocean.mp3";
	bgm[610] = MUS_DIR "weird/9_intro.mp3";
	bgm_start[610] = 24019;
	bgm_end[610] = 31943;
	
	bgm[611] = MUS_DIR "weird/9_boss.mp3";
	
	bgm[612] = MUS_DIR "weird/10_intro.mp3";
	bgm_start[612] = 25284;
	bgm_end[612] = 27798;
	
	bgm[613] = MUS_DIR "weird/10_boss.mp3";
	bgm_start[613] = 8999;
	bgm_end[613] = 76963;
	
	// same structure i guess?
	bgm[614] = MUS_DIR "weird/11_boss_2.mp3";
	bgm[615] = MUS_DIR "weird/11_intro.mp3";
	bgm_start[615] = 42881;
	bgm_end[615] = 70250-10;
	
	bgm[616] = MUS_DIR "weird/11_boss.mp3";
	bgm_start[616] = 3438;
	bgm_end[616] = 140522;
	
	bgm[617] = MUS_DIR "weird/bgmrs.ogg";
	bgm_start[617] = 44300;
	bgm_end[617] = 103380;
	
	bgm[618] = MUS_DIR "weird/bgms3m.ogg";
	bgm_start[618] = 44300;
	bgm_end[618] = 103380;
	
	bgm[619] = MUS_DIR "weird/12_nitro.ogg";
	bgm_start[619] = 23283;
	bgm_end[619] = 35027-10;
	
	bgm[620] = MUS_DIR "weird/12_boss.ogg";
	bgm[621] = MUS_DIR "weird/12_boss_2.ogg";
	
	bgm[622] = MUS_DIR "weird/bossnan_intro.ogg";
	bgm_start[22] = 36566;
	bgm_end[22] = 54835;
	
	bgm[623] = MUS_DIR "weird/bossnan.ogg";
	bgm_start[623] = 16805;
	bgm_end[623] = 202583;
	
	bgm[624] = MUS_DIR "weird/dualshock_intro.ogg";
	bgm_start[624] = 36570;
	bgm_end[624] = 54830;
	
	bgm[625] = MUS_DIR "weird/dualshock.ogg";
	
	bgm[651] = MUS_DIR "weird/game_select_1.mp3";
	bgm[652] = MUS_DIR "weird/game_select_2.mp3";
	bgm[653] = MUS_DIR "weird/game_select_3.mp3";
	bgm[654] = MUS_DIR "weird/game_select_4.mp3";
	
	bgm[655] = MUS_DIR "weird/game_select_5.ogg";
	bgm[656] = MUS_DIR "weird/game_select_6.mp3";
	bgm[657] = MUS_DIR "weird/game_select_7.mp3";
	bgm[658] = MUS_DIR "weird/game_select_8.mp3";
	
	bgm[659] = MUS_DIR "weird/game_select_9.mp3";
	bgm[660] = MUS_DIR "weird/game_select_10.mp3";
	bgm[661] = MUS_DIR "weird/game_select_11.mp3";
	
	bgm[662] = MUS_DIR "weird/game_select_rs.ogg";
	bgm[663] = MUS_DIR "weird/game_select_s3m.ogg";
	bgm[664] = MUS_DIR "weird/game_select_12.ogg";
	
	bgm[668] = MUS_DIR "weird/AgsNaN.ogg";
	
	bgm[701] = MUS_DIR "weird/win_1.mp3";
	bgm[702] = MUS_DIR "weird/win_2.mp3";
	bgm[703] = MUS_DIR "weird/win_3.mp3";
	bgm[704] = MUS_DIR "weird/win_4.mp3";
	
	bgm[705] = MUS_DIR "weird/win_5.ogg";
	bgm[706] = MUS_DIR "weird/win_6.ogg";
	bgm[707] = MUS_DIR "weird/win_7.ogg";
	bgm[708] = MUS_DIR "weird/win_8.ogg";
	
	bgm[709] = MUS_DIR "weird/9_fanfare.ogg";
	bgm[710] = MUS_DIR "weird/10_fanfare.ogg";
	bgm[711] = MUS_DIR "weird/11_fanfare.ogg";
	bgm[712] = MUS_DIR "weird/12_fanfare.ogg";
	
	bgm[717] = MUS_DIR "weird/winrs.ogg";
	bgm[718] = MUS_DIR "weird/wins3m.ogg";
	bgm[719] = MUS_DIR "weird/bossnan_win.ogg";
	
	bgm[751] = MUS_DIR "weird/level_select_1.mp3";
	bgm[752] = MUS_DIR "weird/level_select_2.mp3";
	bgm[753] = MUS_DIR "weird/level_select_3.mp3";
	bgm[754] = MUS_DIR "weird/level_select_4.mp3";
	
	bgm[755] = MUS_DIR "weird/level_select_5.mp3";
	bgm[756] = MUS_DIR "weird/level_select_6.mp3";
	bgm[757] = MUS_DIR "weird/level_select_7.mp3";
	bgm[758] = MUS_DIR "weird/level_select_8.mp3";
	
	bgm[759] = MUS_DIR "weird/level_select_9.mp3";
	bgm[760] = MUS_DIR "weird/level_select_10.mp3";
	bgm[761] = MUS_DIR "weird/level_select_11.mp3";
	
	bgm[762] = MUS_DIR "weird/level_select_rs.ogg";
	bgm[763] = MUS_DIR "weird/level_select_s3m.ogg";
	bgm[764] = MUS_DIR "weird/level_select_12.ogg";
}

int LoadSFX(SoundEffect *sfx, const void *data, int size)
{
    sfx->pcm_size = size * 20;
	sfx->pcm = memalign(32, sfx->pcm_size);

    if(!sfx->pcm) return 0;
    if(DecodeAudio((void *)data,size,sfx->pcm,&sfx->pcm_size,&sfx->freq,&sfx->stereo) != 0)
    {
        free(sfx->pcm);
        sfx->pcm = NULL;
        return 0;
    }
	
	void *small = memalign(32, sfx->pcm_size);
	if (small)
	{
		memcpy(small, sfx->pcm, sfx->pcm_size);
		free(sfx->pcm);
		sfx->pcm = small;
	}
	
    return 1;
}

void init_sfx()
{
	LoadSFX(&sfx_flag, flag_bin, flag_bin_size);
	LoadSFX(&sfx_unflag, unflag_bin, unflag_bin_size);
	LoadSFX(&sfx_9move, nine_move_bin, nine_move_bin_size);
	LoadSFX(&sfx_9stop, nine_stop_bin, nine_stop_bin_size);
	LoadSFX(&sfx_10bump, ten_bump_bin, ten_bump_bin_size);
	LoadSFX(&sfx_10reset, ten_reset_bin, ten_reset_bin_size);
	LoadSFX(&sfx_mine, game_mine_bin, game_mine_bin_size);
	LoadSFX(&sfx_explosion, game_explosion_bin, game_explosion_bin_size);
	LoadSFX(&sfx_11open, eleven_open_bin, eleven_open_bin_size);
	LoadSFX(&sfx_11bonk, eleven_bonk_bin, eleven_bonk_bin_size);
	LoadSFX(&sfx_buy, cash_register_bin, cash_register_bin_size);
	LoadSFX(&sfx_level, level_start_bin, level_start_bin_size);
	LoadSFX(&sfx_level2, level_start2_bin, level_start2_bin_size);
	LoadSFX(&sfx_gamestart, game_start_bin, game_start_bin_size);
	LoadSFX(&sfx_beep, beep_bin, beep_bin_size);
	LoadSFX(&sfx_blackout, blackout_bin, blackout_bin_size);
	LoadSFX(&sfx_f9ice, fnine_ice_bin, fnine_ice_bin_size);
	LoadSFX(&sfx_siren, siren_bin, siren_bin_size);
	LoadSFX(&sfx_trophy, trophy_bin, trophy_bin_size);
}

int RandRange(int min, int max)
{
	int rndom;
	rndom = rand() % (max-min+1) + min;
	return rndom;
}

int max(int min, int max)
{
	int biggest;
	biggest = (min > max) ? min : max;
	
	return biggest;
}

void PlayBGM(int id, int inf)
{
	int temp = 0;
	
	if(global_route == 1) temp = 200;
	else if(global_route == 2) temp = 400;
	else if(global_route == 3) temp = 600;
	
	if((id>=176 && id!=193) || id==99 || id==100 || id==9) temp = 0;
	
	FILE *fp = fopen(bgm[temp+id], "rb");
	
	if(!fp)
    {
        DebugLog("Error! No music found.\n");
        return;
    }
	
    PlayAudiofd(fp, 0, inf ? AUDIO_INFINITE_TIME : AUDIO_ONE_TIME);
    current_bgm = temp+id;
	
	DebugLog("FILE: %s\n", bgm[temp+id]);
	DebugLog("START: %d  ---  ", bgm_start[temp+id]);
	DebugLog("END: %d\n", bgm_end[temp+id]);
}

void UpdateBGM(void)
{
	s32 temp_t = GetTimeAudio();
	int tempzz = 50;
	if(temp_t >= bgm_end[current_bgm]-tempzz) SetTimeAudio(bgm_start[current_bgm]-tempzz);
}

void PlaySFX(SoundEffect *sfx)
{
	int voice = SND_GetFirstUnusedVoice();
    if (voice < 1) return;
	
    SND_SetVoice(voice, sfx->stereo ? VOICE_STEREO_16BIT : VOICE_MONO_16BIT,
        sfx->freq, 0, sfx->pcm, sfx->pcm_size, 255, 255, NULL);
	
	sfx->voice = voice;
}

void StopSFX(SoundEffect *sfx)
{
    if(sfx->voice >= 1)
    {
        SND_StopVoice(sfx->voice);
        sfx->voice = -1;
    }
}

void Load_PNG()
{
	pngLoadFromBuffer(captain_sheet_bin, captain_sheet_bin_size, &spritesheet[0]);
	pngLoadFromBuffer(tiles_sheet_bin, tiles_sheet_bin_size, &spritesheet[1]);
	pngLoadFromBuffer(ui_sheet_bin, ui_sheet_bin_size, &spritesheet[2]);
	pngLoadFromBuffer(boss_sheet_bin, boss_sheet_bin_size, &spritesheet[3]);
	pngLoadFromBuffer(boss1_sheet_bin, boss1_sheet_bin_size, &spritesheet[4]);
	pngLoadFromBuffer(dualboss_sheet_bin, dualboss_sheet_bin_size, &spritesheet[5]);
	pngLoadFromBuffer(cursed_sheet_bin, cursed_sheet_bin_size, &spritesheet[6]);
	pngLoadFromBuffer(background_sheet_bin, background_sheet_bin_size, &spritesheet[7]);
	pngLoadFromBuffer(explosion_bin, explosion_bin_size, &spritesheet[8]);
	pngLoadFromBuffer(menu_sheet_bin, menu_sheet_bin_size, &spritesheet[9]);
	pngLoadFromBuffer(coin_bin, coin_bin_size, &spritesheet[10]);
	pngLoadFromBuffer(buttons_bin, buttons_bin_size, &spritesheet[11]);
	pngLoadFromBuffer(hats_sheet_bin, hats_sheet_bin_size, &spritesheet[12]);
	// WE ARE SKIPPING 13 cuz its reserved for custom captain spritesheet.
	pngLoadFromBuffer(explosion_anti_bin, explosion_anti_bin_size, &spritesheet[14]);
	pngLoadFromBuffer(shopkeeper_sheet_bin, shopkeeper_sheet_bin_size, &spritesheet[15]);
	pngLoadFromBuffer(end1_bin, end1_bin_size, &spritesheet[16]);
	pngLoadFromBuffer(end2_bin, end2_bin_size, &spritesheet[17]);
	pngLoadFromBuffer(end3_bin, end3_bin_size, &spritesheet[18]);
	pngLoadFromBuffer(shopbg_bin, shopbg_bin_size, &spritesheet[19]);
	pngLoadFromBuffer(boss_render_bin, boss_render_bin_size, &spritesheet[20]);
	pngLoadFromBuffer(tiles_sheet2_bin, tiles_sheet2_bin_size, &spritesheet[21]);
	pngLoadFromBuffer(logo_bin, logo_bin_size, &spritesheet[22]);
	pngLoadFromBuffer(tiles_shit_bin, tiles_shit_bin_size, &spritesheet[23]);
	pngLoadFromBuffer(test_bin, test_bin_size, &spritesheet[24]);
	pngLoadFromBuffer(uitest_bin, uitest_bin_size, &spritesheet[25]);
	pngLoadFromBuffer(dialogues_bin, dialogues_bin_size, &spritesheet[26]);
}

void ReplaceBGM(int music)
{
	PlayBGM(music, 1);
}

bool FindMusic(const char *base, char *out_path)
{
    sprintf(out_path, "%s.mp3", base);
    FILE *fp = fopen(out_path, "rb");

    if(!fp)
    {
        sprintf(out_path, "%s.ogg", base);
        fp = fopen(out_path, "rb");
    }

    if(fp)
    {
        fclose(fp);
        return true;
    }

    return false;
}

void DemoCompleteCallback(msgButton button, void *usrData)
{
    sysProcessExit(0);
}

void EmptyDialogCallback(msgButton button, void *usrData)
{
    // ehhehe fuck this shit
}

void Initialize()
{
	DebugLog("Game initialization...\n");
	u32 spu;
	sysSpuImage spu_image;
	sysSpuInitialize(1, 5);
	sysSpuRawCreate(&spu, NULL);
	sysSpuImageImport(&spu_image, spu_soundmodule_bin, 0);
	sysSpuRawImageLoad(spu, &spu_image);
	SND_Init(spu);
	
	SetupLogoFlags();
	for(int i = 0; i < 8; i++)
	{
		ranks_ep_1[i] = -1;
		ranks_ep_2[i] = -1;
		ranks_ep_3[i] = -1;
		ranks_ep_4[i] = -1;
		ranks_ep_5[i] = -1;
		ranks_ep_6[i] = -1;
		ranks_ep_7[i] = -1;
	}
}

void HolyShit()
{
	DebugLog("PS3 Buzzer should be triggered. If not, well, idrk then\n");
	lv2syscall3(392, 0x1004, 0xA, 0x1B6);
}

void syscall2_0()
{
	lv2syscall2(386, 1, 1);
}
void syscall2_1()
{
	lv2syscall2(386, 1, 0);
}
void syscall2_2()
{
	lv2syscall2(386, 2, 1);
}
void syscall2_3()
{
	lv2syscall2(386, 2, 0);
}

void HolyShit2(int type)
{
	if(type == 0)
	{
		DebugLog("PS3 LED should be GREEN.\n");
		syscall2_0();
		syscall2_3();
	}
	else if(type == 1)
	{
		DebugLog("PS3 LED should be RED.\n");
		syscall2_1();
		syscall2_2();
	}
	else
	{
		DebugLog("PS3 LED should be YELLOW.\n");
		syscall2_0();
		syscall2_2();
	}
}

void DebugLog(const char *format, ...)
{
	char buffer[1024];

    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
	
	printf(buffer);
	
	if(doLogs)
	{
		FILE *fp = fopen("/dev_hdd0/game/MINESWEEP/USRDIR/log.txt", "ab");
		if(fp)
		{
			fprintf(fp, buffer);
			fclose(fp);
		}
	}
}

int LoadImageA(const char *path, pngData *texture)
{
    FILE *fp;
    u8 *buffer;
    long size;
    s32 ret;

    fp = fopen(path, "rb");
    if(!fp)
    {
        DebugLog("LoadImageA: fopen failed\n");
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    buffer = malloc(size);
    if(!buffer)
    {
        DebugLog("LoadImageA: malloc failed\n");
        fclose(fp);
        return 0;
    }

    fread(buffer, 1, size, fp);
    fclose(fp);

    ret = pngLoadFromBuffer(buffer, (u32)size, texture);

    free(buffer);
    return ret == 0;
}

void shutdown_ps3()
{
	lv2syscall4(379, 0x0100, 0, 0, 0);
}