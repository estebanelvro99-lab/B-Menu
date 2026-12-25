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
class BMenuModal : public CCLayerColor {
protected:
    std::string m_tab = "universal";
    std::string m_query = "";
    CCLayerColor* m_winBg = nullptr;
    CCLayerColor* m_sideBg = nullptr;
    CCLayerColor* m_headBg = nullptr;
    CCLayerColor* m_bTop = nullptr;
    CCLayerColor* m_bBot = nullptr;
    CCLayerColor* m_bLeft = nullptr;
    CCLayerColor* m_bRight = nullptr;
    CCNode* m_optNode = nullptr;
    CCNode* m_tabNode = nullptr;
    TextInput* m_search = nullptr;
    CCLabelBMFont* m_status = nullptr;
    float m_scrollY = 0.f;
    float m_maxScroll = 0.f;
    float m_lastY = 0.f;

    bool init() override {
        if (!CCLayerColor::initWithColor(getOpt("cfg_dim") ? ccColor4B{0, 0, 0, 165} : ccColor4B{0, 0, 0, 45})) return false;
        this->setTouchEnabled(true);
        this->setTouchMode(kCCTouchesOneByOne);
        CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -600, true);

        auto ws = CCDirector::sharedDirector()->getWinSize();
        float w = std::min(450.f, ws.width - 30.f);
        float h = std::min(270.f, ws.height - 24.f);
        float x = (ws.width - w) / 2.f;
        float y = (ws.height - h) / 2.f;
        float sideW = 124.f;

        ccColor3B pri = g_priColors[g_priIdx];
        ccColor3B sec = g_secColors[g_secIdx];

        m_winBg = CCLayerColor::create({pri.r, pri.g, pri.b, 242}, w, h);
        m_winBg->setPosition({x, y});
        this->addChild(m_winBg, 1);

        m_sideBg = CCLayerColor::create({(GLubyte)std::max(0, pri.r - 8), (GLubyte)std::max(0, pri.g - 10), (GLubyte)std::max(0, pri.b - 14), 250}, sideW, h - 32.f);
        m_sideBg->setPosition({x, y});
        this->addChild(m_sideBg, 2);

        m_headBg = CCLayerColor::create({(GLubyte)std::max(0, pri.r - 10), (GLubyte)std::max(0, pri.g - 12), (GLubyte)std::max(0, pri.b - 16), 255}, w, 32.f);
        m_headBg->setPosition({x, y + h - 32.f});
        this->addChild(m_headBg, 3);

        m_bTop = CCLayerColor::create({sec.r, sec.g, sec.b, 255}, w, 2.f);
        m_bTop->setPosition({x, y + h});
        this->addChild(m_bTop, 10);

        m_bBot = CCLayerColor::create({sec.r, sec.g, sec.b, 255}, w, 2.f);
        m_bBot->setPosition({x, y - 2.f});
        this->addChild(m_bBot, 10);

        m_bLeft = CCLayerColor::create({sec.r, sec.g, sec.b, 255}, 2.f, h + 4.f);
        m_bLeft->setPosition({x - 2.f, y - 2.f});
        this->addChild(m_bLeft, 10);

        m_bRight = CCLayerColor::create({sec.r, sec.g, sec.b, 255}, 2.f, h + 4.f);
        m_bRight->setPosition({x + w, y - 2.f});
        this->addChild(m_bRight, 10);

        auto title = CCLabelBMFont::create("B menu", "bigFont.fnt");
        title->setScale(0.55f);
        title->setAnchorPoint({0.f, 0.5f});
        title->setPosition({x + 12.f, y + h - 16.f});
        this->addChild(title, 11);

        m_status = CCLabelBMFont::create("", "chatFont.fnt");
        m_status->setScale(0.58f);
        m_status->setAnchorPoint({1.f, 0.5f});
        m_status->setPosition({x + w - 38.f, y + h - 16.f});
        this->addChild(m_status, 11);

        auto cMenu = CCMenu::create();
        cMenu->setPosition({0.f, 0.f});
        cMenu->setTouchPriority(-605);
        this->addChild(cMenu, 12);

        auto cBox = CCLayerColor::create({40, 50, 65, 230}, 22.f, 22.f);
        cBox->ignoreAnchorPointForPosition(false);
        cBox->setAnchorPoint({0.5f, 0.5f});
        auto cLbl = CCLabelBMFont::create("X", "bigFont.fnt");
        cLbl->setScale(0.48f);
        cLbl->setPosition({11.f, 11.f});
        cBox->addChild(cLbl);

        auto cBtn = CCMenuItemSpriteExtra::create(cBox, this, menu_selector(BMenuModal::onClose));
        cBtn->setPosition({x + w - 16.f, y + h - 16.f});
        cMenu->addChild(cBtn);

        m_tabNode = CCNode::create();
        m_tabNode->setPosition({x, y});
        this->addChild(m_tabNode, 5);

        m_search = TextInput::create(sideW - 14.f, "Buscar...", "chatFont.fnt");
        m_search->setPosition({x + sideW / 2.f, y + 18.f});
        m_search->setScale(0.85f);
        m_search->setCallback([this](const std::string& t) {
            m_query = t;
            m_scrollY = 0.f;
            this->buildOptions();
        });
        this->addChild(m_search, 12);

        float cw = w - sideW - 8.f;
        float ch = h - 40.f;
        auto stencil = CCLayerColor::create({255, 255, 255, 255}, cw, ch);
        auto clip = CCClippingNode::create(stencil);
        clip->setPosition({x + sideW + 4.f, y + 4.f});
        this->addChild(clip, 5);

        m_optNode = CCNode::create();
        m_optNode->setContentSize({cw, ch});
        clip->addChild(m_optNode);

        this->refreshUI();
        this->buildOptions();
        return true;
    }
    void refreshUI() {
        ccColor3B pri = g_priColors[g_priIdx];
        ccColor3B sec = g_secColors[g_secIdx];

        m_winBg->setColor(pri);
        m_sideBg->setColor({(GLubyte)std::max(0, pri.r - 8), (GLubyte)std::max(0, pri.g - 10), (GLubyte)std::max(0, pri.b - 14)});
        m_headBg->setColor({(GLubyte)std::max(0, pri.r - 10), (GLubyte)std::max(0, pri.g - 12), (GLubyte)std::max(0, pri.b - 16)});
        m_status->setColor(sec);

        bool bOn = getOpt("cfg_borders");
        m_bTop->setVisible(bOn); m_bBot->setVisible(bOn); m_bLeft->setVisible(bOn); m_bRight->setVisible(bOn);
        m_bTop->setColor(sec); m_bBot->setColor(sec); m_bLeft->setColor(sec); m_bRight->setColor(sec);

        const char* lNames[4] = {"ES", "EN", "PT", "FR"};
        m_status->setString(fmt::format("Speed: {:.1f}x | {}", g_speedVal, lNames[(int)g_lang]).c_str());

        m_tabNode->removeAllChildren();
        auto tMenu = CCMenu::create();
        tMenu->setPosition({0.f, 0.f});
        tMenu->setTouchPriority(-605);
        m_tabNode->addChild(tMenu);

        const char* ids[5] = {"universal", "nivel", "jugador", "editor", "config"};
        const char* lbls[5][4] = {
            {"Universal", "Universal", "Universal", "Universel"},
            {"Nivel", "Level", "Nivel", "Niveau"},
            {"Jugador", "Player", "Jogador", "Joueur"},
            {"Editor", "Editor", "Editor", "Editeur"},
            {"Config", "Settings", "Config", "Config"}
        };

        auto ws = CCDirector::sharedDirector()->getWinSize();
        float h = std::min(270.f, ws.height - 24.f);
        float startY = h - 50.f;

        for (int i = 0; i < 5; ++i) {
            bool act = (m_tab == ids[i] && m_query.empty());
            auto box = CCLayerColor::create(act ? ccColor4B{sec.r, sec.g, sec.b, 55} : ccColor4B{255, 255, 255, 16}, 110.f, 27.f);
            if (act) {
                auto bar = CCLayerColor::create({sec.r, sec.g, sec.b, 255}, 3.f, 27.f);
                box->addChild(bar);
            }
            auto l = CCLabelBMFont::create(lbls[i][(int)g_lang], "bigFont.fnt");
            l->setScale(0.37f);
            l->setColor(act ? ccColor3B{255, 255, 255} : ccColor3B{195, 205, 220});
            l->setAnchorPoint({0.f, 0.5f});
            l->setPosition({10.f, 13.5f});
            box->addChild(l);

            auto btn = CCMenuItemSpriteExtra::create(box, this, menu_selector(BMenuModal::onTab));
            btn->setID(ids[i]);
            btn->setPosition({62.f, startY - (i * 33.f)});
            tMenu->addChild(btn);
        }
    }

    void onTab(CCObject* s) {
        m_tab = static_cast<CCMenuItemSpriteExtra*>(s)->getID();
        m_query = "";
        if (m_search) m_search->setString("");
        m_scrollY = 0.f;
        this->refreshUI();
        this->buildOptions();
    }
    void buildOptions() {
        m_optNode->removeAllChildren();
        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        menu->setTouchPriority(-604);
        m_optNode->addChild(menu);

        float cw = m_optNode->getContentSize().width;
        float ch = m_optNode->getContentSize().height;
        int li = (int)g_lang;
        ccColor3B sec = g_secColors[g_secIdx];

        std::string qLow = m_query;
        std::transform(qLow.begin(), qLow.end(), qLow.begin(), ::tolower);

        std::vector<MenuOption> list;
        for (const auto& o : g_options) {
            if (!qLow.empty()) {
                std::string nLow = o.names[li];
                std::transform(nLow.begin(), nLow.end(), nLow.begin(), ::tolower);
                if (nLow.find(qLow) != std::string::npos) list.push_back(o);
            } else if (o.category == m_tab) {
                list.push_back(o);
            }
        }

        float rowH = 28.f;
        m_maxScroll = std::max(0.f, (list.size() * rowH) - ch + 10.f);
        m_scrollY = std::clamp(m_scrollY, 0.f, m_maxScroll);

        for (size_t i = 0; i < list.size(); ++i) {
            const auto& o = list[i];
            float ry = ch - 18.f - (i * rowH) + m_scrollY;

            auto bg = CCLayerColor::create({255, 255, 255, (GLubyte)(i % 2 == 0 ? 12 : 6)}, cw - 6.f, rowH - 3.f);
            bg->setPosition({3.f, ry - 12.f});
            m_optNode->addChild(bg);

            auto lbl = CCLabelBMFont::create(o.names[li].c_str(), "bigFont.fnt");
            lbl->setScale(getOpt("cfg_compact") ? 0.30f : 0.34f);
            lbl->setAnchorPoint({0.f, 0.5f});
            lbl->setPosition({8.f, ry});
            lbl->setColor(o.isCheatRed ? ccColor3B{255, 70, 70} : ccColor3B{255, 255, 255});
            m_optNode->addChild(lbl);

            if (o.category == "config" && (o.id == "cfg_pri" || o.id == "cfg_sec" || o.id == "cfg_lang" ||
                o.id == "cfg_ball_up" || o.id == "cfg_ball_dn" || o.id == "cfg_spd_up" ||
                o.id == "cfg_spd_dn" || o.id == "cfg_spd_rst" || o.id == "cfg_reset")) {
                auto box = CCLayerColor::create({sec.r, sec.g, sec.b, 200}, 44.f, 18.f);
                auto ok = CCLabelBMFont::create("OK", "bigFont.fnt");
                ok->setScale(0.32f);
                ok->setColor({10, 15, 25});
                ok->setPosition({22.f, 9.f});
                box->addChild(ok);

                auto btn = CCMenuItemSpriteExtra::create(box, this, menu_selector(BMenuModal::onAction));
                btn->setID(o.id);
                btn->setPosition({cw - 30.f, ry});
                menu->addChild(btn);
            } else {
                auto tog = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(BMenuModal::onToggle), 0.58f);
                tog->setID(o.id);
                tog->toggle(getOpt(o.id));
                tog->setPosition({cw - 22.f, ry});
                menu->addChild(tog);
            }
        }
    }
    void onToggle(CCObject* s) {
        auto t = static_cast<CCMenuItemToggler*>(s);
        std::string id = t->getID();
        setOpt(id, !t->isToggled());
        if (getOpt("cfg_sound")) FMODAudioEngine::sharedEngine()->playEffect("crystal01.ogg");
        if (id == "cfg_borders" || id == "cfg_compact") { this->refreshUI(); this->buildOptions(); }
    }

    void onAction(CCObject* s) {
        std::string id = static_cast<CCMenuItemSpriteExtra*>(s)->getID();
        if (id == "cfg_pri") g_priIdx = (g_priIdx + 1) % g_priColors.size();
        else if (id == "cfg_sec") g_secIdx = (g_secIdx + 1) % g_secColors.size();
        else if (id == "cfg_lang") g_lang = (MenuLang)(((int)g_lang + 1) % 4);
        else if (id == "cfg_ball_up") g_ballScale = std::min(1.8f, g_ballScale + 0.15f);
        else if (id == "cfg_ball_dn") g_ballScale = std::max(0.5f, g_ballScale - 0.15f);
        else if (id == "cfg_spd_up") g_speedVal = std::min(3.0f, g_speedVal + 0.1f);
        else if (id == "cfg_spd_dn") g_speedVal = std::max(0.1f, g_speedVal - 0.1f);
        else if (id == "cfg_spd_rst") g_speedVal = 1.0f;
        else if (id == "cfg_reset") { g_states.clear(); g_speedVal = 1.0f; g_ballScale = 1.0f; g_priIdx = 0; g_secIdx = 0; }

        if (getOpt("cfg_sound")) FMODAudioEngine::sharedEngine()->playEffect("crystal01.ogg");
        this->refreshUI();
        this->buildOptions();
    }

    bool ccTouchBegan(CCTouch* t, CCEvent*) override { m_lastY = t->getLocation().y; return true; }
    void ccTouchMoved(CCTouch* t, CCEvent*) override {
        if (m_maxScroll <= 0.f) return;
        float cy = t->getLocation().y;
        m_scrollY = std::clamp(m_scrollY + (cy - m_lastY), 0.f, m_maxScroll);
        m_lastY = cy;
        this->buildOptions();
    }
    void onClose(CCObject*) { this->removeFromParentAndCleanup(true); }
    void onExit() override { CCDirector::sharedDirector()->getTouchDispatcher()->removeDelegate(this); CCLayerColor::onExit(); }

public:
    static BMenuModal* create() {
        auto r = new BMenuModal();
        if (r && r->init()) { r->autorelease(); return r; }
        CC_SAFE_DELETE(r); return nullptr;
    }
};
