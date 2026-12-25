#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/EditLevelLayer.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/GameObject.hpp>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <chrono>
#include <cmath>

using namespace geode::prelude;

enum class MenuLang { ES = 0, EN = 1, PT = 2, FR = 3 };

struct MenuOption {
    std::string id;
    std::string category;
    std::string names[4];
    bool isCheatRed;
    bool defaultVal;
};

static MenuLang g_lang = MenuLang::ES;
static int g_priIdx = 0;
static int g_secIdx = 0;
static float g_speedVal = 1.0f;
static float g_ballScale = 1.0f;

static const std::vector<ccColor3B> g_priColors = {
    {24, 32, 44}, {10, 10, 14}, {14, 24, 48}, {28, 16, 40}, {16, 34, 28}, {38, 16, 20}
};

static const std::vector<ccColor3B> g_secColors = {
    {0, 216, 255}, {20, 65, 145}, {235, 55, 80}, {45, 215, 125}, {165, 80, 250}, {245, 185, 40}
};

static std::vector<MenuOption> g_options = {
    {"speedhack", "universal", {"Speedhack", "Speedhack", "Speedhack", "Speedhack"}, true, false},
    {"noclip", "universal", {"Noclip", "Noclip", "Noclip", "Noclip"}, true, false},
    {"cbs", "universal", {"CBS (Click Between Steps)", "CBS", "CBS", "CBS"}, true, false},
    {"cbf", "universal", {"CBF (Click Between Frames)", "CBF", "CBF", "CBF"}, true, false},
    {"cos", "universal", {"COS (Click On Steps 240)", "COS 240", "COS 240", "COS 240"}, false, true},
    {"frame_extrap", "universal", {"Extrapolacion Frames (240 Vis)", "Frame Extrapolation (240)", "Extrapolacao Frames", "Extrapolation Images"}, false, true},
    {"safe_mode", "universal", {"Safe Mode (Sin Guardar)", "Safe Mode", "Safe Mode", "Mode Sur"}, false, false},
    {"auto_safe", "universal", {"Auto Safe Mode", "Auto Safe Mode", "Auto Safe Mode", "Auto Mode Sur"}, false, true},
    {"show_cps", "universal", {"Mostrar Contador CPS", "Show CPS", "Mostrar CPS", "Afficher CPS"}, false, true},
    {"show_fps", "universal", {"Mostrar FPS Visuales", "Show Visual FPS", "Mostrar FPS", "Afficher FPS"}, false, false},
    {"show_timer", "universal", {"Cronometro de Sesion", "Session Timer", "Cronometro", "Chronometre"}, false, true},
    {"fast_retry", "universal", {"Reinicio Instantaneo", "Instant Respawn", "Reinicio Rapido", "Reapparition Rapide"}, false, false},
    {"no_music_pause", "universal", {"Musica en Pausa", "Pause Music", "Musica Pausa", "Musique Pause"}, false, false},
    {"unlock_icons", "universal", {"Desbloquear Iconos Visual", "Icon Unlocker", "Desbloquear Icones", "Debloquer Icones"}, true, false},
    {"practice_music", "universal", {"Musica Normal en Practica", "Practice Music", "Musica Pratica", "Musique Pratique"}, false, false},
    {"show_hitboxes", "nivel", {"Show Hitboxes", "Show Hitboxes", "Mostrar Hitboxes", "Afficher Hitboxes"}, false, false},
    {"hitboxes_death", "nivel", {"Hitboxes al Morir", "Hitboxes On Death", "Hitboxes ao Morrer", "Hitboxes Mort"}, false, false},
    {"hide_particles", "nivel", {"Hide Particles", "Hide Particles", "Ocultar Particulas", "Masquer Particules"}, false, false},
    {"no_glow", "nivel", {"No Glow (Sin Brillo)", "No Glow", "Sem Brilho", "Sans Lueur"}, false, false},
    {"no_pulse_orbs", "nivel", {"No Pulse Orbs", "No Pulse Orbs", "Sem Pulso Orbes", "Pas Pulsation Orbes"}, false, false},
    {"no_pulse_obj", "nivel", {"No Pulse Objetos", "No Object Pulse", "Sem Pulso Objetos", "Pas Pulsation Objets"}, false, false},
    {"no_shake", "nivel", {"Sin Temblor Camara", "No Camera Shake", "Sem Tremor", "Sans Tremblement"}, false, false},
    {"hide_progress", "nivel", {"Ocultar Barra Progreso", "Hide Progress Bar", "Ocultar Barra", "Masquer Barre"}, false, false},
    {"hide_percent", "nivel", {"Ocultar Porcentaje", "Hide Percentage", "Ocultar Porcentagem", "Masquer Pourcentage"}, false, false},
    {"hide_attempts", "nivel", {"Ocultar Intentos", "Hide Attempts", "Ocultar Tentativas", "Masquer Essais"}, false, false},
    {"no_portal_flash", "nivel", {"Sin Destello Portales", "No Portal Flash", "Sem Brilho Portais", "Sans Flash Portail"}, false, false},
    {"no_bg_flash", "nivel", {"Sin Flashes Fondo", "No BG Flash", "Sem Flash Fundo", "Sans Flash Fond"}, false, false},
    {"force_ldm", "nivel", {"Forzar Bajo Detalle", "Force LDM", "Forcar LDM", "Forcer LDM"}, false, false},
    {"no_mirror", "nivel", {"Desactivar Portal Espejo", "No Mirror Portal", "Sem Portal Espelho", "Sans Portail Miroir"}, true, false},
    {"hide_pause", "nivel", {"Ocultar Boton Pausa", "Hide Pause Button", "Ocultar Pausa", "Masquer Pause"}, false, false},
    {"trail_always", "jugador", {"Estela Siempre Activa", "Trail Always On", "Rastro Ativo", "Trainee Active"}, false, false},
    {"no_trail", "jugador", {"Ocultar Estela", "Hide Trail", "Ocultar Rastro", "Masquer Trainee"}, false, false},
    {"no_wave_trail", "jugador", {"Sin Estela Wave", "No Wave Trail", "Sem Rastro Wave", "Sans Trainee Wave"}, false, false},
    {"solid_wave", "jugador", {"Wave Solido", "Solid Wave", "Wave Solido", "Wave Solide"}, false, false},
    {"hide_player", "jugador", {"Jugador Invisible", "Hide Player", "Jogador Invisivel", "Joueur Invisible"}, false, false},
    {"no_death_fx", "jugador", {"Sin Explosion Muerte", "No Death Effect", "Sem Explosao", "Sans Effet Mort"}, false, false},
    {"no_blink", "jugador", {"Sin Parpadeo Respawn", "No Respawn Blink", "Sem Piscar", "Sans Clignotement"}, false, false},
    {"no_robot_fire", "jugador", {"Sin Fuego Robot", "No Robot Fire", "Sem Fogo Robot", "Sans Feu Robot"}, false, false},
    {"no_ship_fire", "jugador", {"Sin Fuego Nave", "No Ship Fire", "Sem Fogo Nave", "Sans Feu Vaisseau"}, false, false},
    {"no_ufo_jump", "jugador", {"Sin Onda UFO", "No UFO Ring", "Sem Onda UFO", "Sans Anneau OVNI"}, false, false},
    {"no_dash_fire", "jugador", {"Sin Fuego Dash Orb", "No Dash Fire", "Sem Fogo Dash", "Sans Feu Dash"}, false, false},
    {"rainbow_p1", "jugador", {"Arcoiris Jugador 1", "Rainbow P1", "Arco-Iris P1", "Arc-en-ciel J1"}, false, false},
    {"rainbow_p2", "jugador", {"Arcoiris Jugador 2", "Rainbow P2", "Arco-Iris P2", "Arc-en-ciel J2"}, false, false},
    {"mini_vis", "jugador", {"Icono Mini Visual", "Visual Mini", "Mini Visual", "Mini Visuel"}, false, false},
    {"giant_vis", "jugador", {"Icono Gigante Visual", "Visual Giant", "Gigante Visual", "Geant Visuel"}, false, false},
    {"verify_hack", "editor", {"Saltar Verificacion", "Verify Hack", "Pular Verificacao", "Sauter Verification"}, true, true},
    {"object_limit", "editor", {"Objetos Ilimitados", "Unlimited Objects", "Objetos Ilimitados", "Objets Illimites"}, true, true},
    {"level_ext", "editor", {"Extension Nivel (+12 Min)", "Level Extension (+12m)", "Extensao Nivel (+12m)", "Extension Niveau (+12m)"}, true, true},
    {"free_scroll", "editor", {"Camara Libre Editor", "Free Scroll", "Camera Livre", "Defilement Libre"}, false, false},
    {"zoom_bypass", "editor", {"Zoom Infinito Editor", "Zoom Bypass", "Zoom Infinito", "Zoom Infini"}, false, true},
    {"copy_hack", "editor", {"Copiar Cualquier Nivel", "Copy Hack", "Copiar Nivel", "Copier Niveau"}, true, true},
    {"no_ui_test", "editor", {"Ocultar UI al Probar", "Hide Playtest UI", "Ocultar UI Teste", "Masquer UI Test"}, false, false},
    {"hb_editor", "editor", {"Hitboxes en Editor", "Editor Hitboxes", "Hitboxes Editor", "Hitboxes Editeur"}, false, false},
    {"smooth_test", "editor", {"Testeo Fluido 240", "Smooth Playtest", "Teste Fluido", "Test Fluide"}, false, true},
    {"custom_bypass", "editor", {"Limite Objetos Custom", "Custom Obj Bypass", "Objetos Custom", "Objets Perso"}, true, true},
    {"slider_limit", "editor", {"Desbloquear Sliders", "Slider Bypass", "Desbloquear Sliders", "Debloquer Curseurs"}, true, false},
    {"rotate_all", "editor", {"Rotar Todos Objetos", "Rotate All", "Rotacionar Tudo", "Pivoter Tout"}, true, false},
    {"scale_bypass", "editor", {"Escala Libre", "Scale Bypass", "Escala Livre", "Echelle Libre"}, true, false},
    {"no_grid", "editor", {"Ocultar Cuadricula", "Hide Grid", "Ocultar Grade", "Masquer Grille"}, false, false},
    {"obj_info", "editor", {"Info Extra Objetos", "Object Info", "Info Objetos", "Infos Objets"}, false, false},
    {"cfg_pri", "config", {"Color Principal (Fondo)", "Primary Color", "Cor Principal", "Couleur Principale"}, false, false},
    {"cfg_sec", "config", {"Color Secundario (Borde)", "Secondary Color", "Cor Secundaria", "Couleur Secondaire"}, false, false},
    {"cfg_lang", "config", {"Idioma: ES / EN / PT / FR", "Language: EN / ES / PT / FR", "Idioma: PT / ES / EN / FR", "Langue: FR / ES / EN / PT"}, false, false},
    {"cfg_ball_up", "config", {"Agrandar Bola Menu (+)", "Ball Size (+)", "Aumentar Bola (+)", "Taille Boule (+)"}, false, false},
    {"cfg_ball_dn", "config", {"Achicar Bola Menu (-)", "Ball Size (-)", "Diminuir Bola (-)", "Taille Boule (-)"}, false, false},
    {"cfg_spd_up", "config", {"Subir Speedhack (+0.1x)", "Speedhack (+0.1x)", "Speedhack (+0.1x)", "Speedhack (+0.1x)"}, false, false},
    {"cfg_spd_dn", "config", {"Bajar Speedhack (-0.1x)", "Speedhack (-0.1x)", "Speedhack (-0.1x)", "Speedhack (-0.1x)"}, false, false},
    {"cfg_spd_rst", "config", {"Reset Speedhack (1.0x)", "Reset Speed (1.0x)", "Reset Speed (1.0x)", "Reset Speed (1.0x)"}, false, false},
    {"cfg_hide_ball", "config", {"Ocultar Bola al Jugar", "Hide Ball in Level", "Ocultar Bola Jogo", "Masquer Boule Jeu"}, false, false},
    {"cfg_dim", "config", {"Fondo Oscuro Menu", "Dark Dim Behind", "Fundo Escuro", "Fond Sombre"}, false, true},
    {"cfg_compact", "config", {"Texto Compacto", "Compact Text", "Texto Compacto", "Texte Compact"}, false, false},
    {"cfg_borders", "config", {"Bordes Neon Menu", "Neon Borders", "Bordas Neon", "Bordures Neon"}, false, true},
