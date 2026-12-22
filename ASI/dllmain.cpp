#include <windows.h>
#include <fstream>
#include <cstdint>
#include <iomanip>
#include "discord_rpc.h"
#include <ctime>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <atomic>

// Shared diagnostic logging
std::mutex logMutex;
std::ofstream sharedLog;

void WriteDiagnosticLog(const std::string& message)
{
    std::lock_guard<std::mutex> lock(logMutex);

    if (sharedLog.is_open())
    {
        sharedLog << message << std::endl;
        sharedLog.flush();
    }

    OutputDebugStringA((message + "\n").c_str());
}

// Diagnose Discord IPC named pipes
void DiagnoseDiscordIPC()
{
    WriteDiagnosticLog("[Discord IPC] Checking Discord pipes...");

    bool foundPipe = false;

    for (int i = 0; i < 10; ++i)
    {
        std::string pipeName =
            "\\\\.\\pipe\\discord-ipc-" + std::to_string(i);

        HANDLE pipe = CreateFileA(
            pipeName.c_str(),
            GENERIC_READ | GENERIC_WRITE,
            0,
            nullptr,
            OPEN_EXISTING,
            0,
            nullptr
        );

        if (pipe != INVALID_HANDLE_VALUE)
        {
            WriteDiagnosticLog(
                "[Discord IPC] Pipe " +
                std::to_string(i) +
                " reachable"
            );

            CloseHandle(pipe);
            foundPipe = true;
            break;
        }

        DWORD error = GetLastError();

        WriteDiagnosticLog(
            "[Discord IPC] Pipe " +
            std::to_string(i) +
            " failed. Windows error: " +
            std::to_string(error)
        );
    }

    if (!foundPipe)
    {
        WriteDiagnosticLog(
            "[Discord IPC] WARNING: No reachable Discord IPC pipes found."
        );
    }
}


// Silent Hill 3 equipped weapon detection
constexpr uintptr_t WEAPON_OFFSETS[] = {
    0x6D2C656,
    0x6D2CABF,
    0x6D2CACE
};

// Legacy weapon detection addresses
constexpr uintptr_t WEAPON_OFFSET_LEGACY = 0x445660;
constexpr uintptr_t WEAPON_OFFSET_MALL = 0x49C020;

const char* GetWeaponName(uint32_t weaponValue)
{
    switch (weaponValue)
    {
    case 0:  return "Unarmed";
    case 1:  return "Handgun";
    case 2:  return "Shotgun";
    case 3:  return "SMG";
    case 4:  return "Knife";
    case 5:  return "Steel Pipe";
    case 6:  return "Katana";
    case 7:  return "Maul";
    case 8:  return "Stun Gun";
    case 10: return "Flamethrower";

    case 17:
    case 18:
        return "Unlimited SMG";

    default:
        return "Unknown Weapon";
    }
}

// Safely read a single-byte weapon ID
bool ReadWeaponByte(uintptr_t address, uint32_t& value)
{
    uint8_t rawValue = 0;
    SIZE_T bytesRead = 0;

    if (!ReadProcessMemory(
        GetCurrentProcess(),
        reinterpret_cast<LPCVOID>(address),
        &rawValue,
        sizeof(rawValue),
        &bytesRead))
    {
        return false;
    }

    if (bytesRead != sizeof(rawValue))
        return false;

    value = static_cast<uint32_t>(rawValue);
    return true;
}

// Check whether the weapon ID is recognized
bool IsValidWeaponID(uint32_t value)
{
    switch (value)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 17:
    case 18:
        return true;

    default:
        return false;
    }
}

// Detect weapon using agreement between three addresses
uint32_t DetectWeapon(uintptr_t baseAddress)
{
    uint32_t values[3] = {
        UINT32_MAX, UINT32_MAX, UINT32_MAX
    };

    bool valid[3] = { false, false, false };

    // Read and validate all three weapon addresses
    for (int i = 0; i < 3; i++)
    {
        valid[i] = ReadWeaponByte(
            baseAddress + WEAPON_OFFSETS[i],
            values[i]
        ) && IsValidWeaponID(values[i]);

        // Normalize suppressed Unlimited SMG
        if (valid[i] && values[i] == 18)
            values[i] = 17;
    }

    // Require at least two matching valid weapon IDs
    for (int i = 0; i < 3; i++)
    {
        if (!valid[i])
            continue;

        for (int j = i + 1; j < 3; j++)
        {
            if (valid[j] && values[i] == values[j])
                return values[i];
        }
    }

    // No reliable agreement
    return UINT32_MAX;
}


const char* GetLocationName(int group, int id)
{
    // Main Menu
    if ((group == 0 && id == 0) ||
        (group == 220 && id == 0) ||
        (group == 220 && id == 5 || id == 7))
        return "Main Menu";

    // Loading In
    if (
        (group == 96 && id == 40)
        ||
        (group == 128 &&
            (id == 5 || id == 15 || id == 18 || id == 19 ||
                id == 20 || id == 23 || id == 25 || id == 32 || id == 36 || id == 37 || id == 38))
        ||
        (group == 220 && (id == 30 || id == 32 || id == 37))
        )
    {
        return "Passing Through the Fog...";
    }

    // Central Square Shopping Center
    if ((group == 128 && id == 8) ||
        (group == 170 && id == 11) ||
        (group == 170 && id == 12))
        return "Central Square Shopping Center";

    // Central Square Shopping Center (Otherworld)
    if ((group == 128 && id == 39) ||
        (group == 170 && id == 10)) 
        return "Central Square Shopping Center (Otherword)";

    if ((group == 128 && (id == 9)) ||
        (group == 220 && id == 8))
        return "Happy Burger";

    // Hazel Street Subway
    if (group == 150 && (id == 8 || id == 13))
        return "Hazel Street Subway";

    // In the Train
    if ((group == 90 && id == 15) ||
        (group == 160 && id == 15))
        return "In the train";

    // Sewers
    if (group == 160 && (id == 16 || id == 17))
        return "Sewers";

    // Construction Site
    if (group == 170 && id == 18)
        return "Construction Site";

    // Hilltop Center
    if (group == 160 && (id == 19 || id == 20 || id == 21))
        return "Hilltop Center";

    // Hilltop Center (Otherworld)
    if (group == 190 &&
        (id == 22 || id == 23 || id == 24 || id == 25))
        return "Hilltop Center (Otherworld)";

    // Bergen Street
    if (group == 170 && id == 26)
        return "Bergen Street";

    // Daisy Villa Apartments
    if (group == 170 && id == 27)
        return "Daisy Villa Apartments";

    // Travel
    if (group == 34 && id == 28)
        return "Driving to Silent Hill";

    // Jack's Inn - Room 106
    if (group == 180 && id == 29)
        return "Jack's Inn - Room 106";

    // Silent Hill
    if (group == 160 && id == 30)
        return "Roaming through Silent Hill";

    if (group == 180 && id == 31)
        return "Heaven's Night";

    // Brookhaven Hospital
    if ((group == 160 && (id == 32 || id == 33 || id == 34 || id == 35)) ||
        (group == 200 && id == 36))
        return "Brookhaven Hospital";

    // Brookhaven Hospital (Otherworld)
    if ((group == 200 && id == 39) ||
        (group == 180 && (id == 37 || id == 38 || id == 39)))
        return "Brookhaven Hospital (Otherworld)";

    // Lakeside Amusement Park
    if ((group == 220 && id == 40 || id == 41 || id == 42) ||
        (group == 180 && id == 42))
        return "Lakeside Amusement Park";

    // Chapel
    if ((group == 128 && id == 43) ||
        (group == 190 && id == 44 || id == 45))
        return "Exploring The Chapel";

    if ((group == 220 && id == 44 || id == 45 || id == 46))
        return "Chapel (Otherworld)";

    return "Unknown Location";
}

constexpr const char* DISCORD_APP_ID = "1533124871838503187";

// Tracks when the game session started
static int64_t gameStartTimestamp = 0;

// Discord RPC connection diagnostics
static std::atomic<bool> discordReady{ false };
static std::atomic<bool> discordErrorReported{ false };

// Discord RPC connection diagnostics

void OnDiscordReady(const DiscordUser* user)
{

    discordReady = true;
    discordErrorReported = false;

    std::string message = "[Discord RPC] Connected successfully";

    if (user && user->username)
        message += std::string(" as ") + user->username;

    WriteDiagnosticLog(message);
}

void OnDiscordDisconnected(int errorCode, const char* message)
{

    discordReady = false;
    discordErrorReported = true;

    WriteDiagnosticLog(
        "[Discord RPC] Disconnected - Code: " +
        std::to_string(errorCode) +
        " Message: " +
        (message ? message : "Unknown")
    );
}

void OnDiscordError(int errorCode, const char* message)
{
    WriteDiagnosticLog(
        "[Discord RPC] Error - Code: " +
        std::to_string(errorCode) +
        " Message: " +
        (message ? message : "Unknown")
    );
}

void InitializeDiscord()
{
    DiscordEventHandlers handlers{};

    // Register Discord RPC callbacks
    handlers.ready = OnDiscordReady;
    handlers.disconnected = OnDiscordDisconnected;
    handlers.errored = OnDiscordError;

    Discord_Initialize(
        DISCORD_APP_ID,
        &handlers,
        0,
        nullptr
    );

    gameStartTimestamp = static_cast<int64_t>(std::time(nullptr));
    
    DiscordRichPresence presence{};

    presence.details = "SH3RichPresence ASI Test";
    presence.state = "Playing as Heather Mason";
    presence.startTimestamp = gameStartTimestamp;

    Discord_UpdatePresence(&presence);
}

void UpdateDiscordPresence(
    const char* locationName,
    float currentHealth,
    const char* weaponName) 
{
    static char healthText[64];
    static char presenceText[128];


    bool isMainMenu =
        strcmp(locationName, "Main Menu") == 0;

    bool isTransition =
        strcmp(locationName, "Passing Through the Fog...") == 0;

    bool hidePlayerStats = isMainMenu || isTransition;

    const char* healthImage = nullptr;
    const char* healthStatus = nullptr;

    if (!hidePlayerStats)
    {
        healthImage = "health_fine";
        healthStatus = "Fine";

        if (currentHealth <= 25.0f)
        {
            healthImage = "health_danger";
            healthStatus = "Danger";
        }
        else if (currentHealth <= 60.0f)
        {
            healthImage = "health_caution";
            healthStatus = "Caution";
        }

        sprintf_s(
            healthText,
            "%s - %.1f%%",
            healthStatus,
            currentHealth
        );
    }

    DiscordRichPresence presence{};

    presence.details = locationName;

    if (!hidePlayerStats)
    {
        if (weaponName != nullptr && weaponName[0] != '\0')
        {
            sprintf_s(
                presenceText,
                "%s | %s",
                healthText,
                weaponName
            );
        }
        else
        {
            // No confirmed weapon yet: display health only
            sprintf_s(
                presenceText,
                "%s",
                healthText
            );
        }

        presence.state = presenceText;
        presence.smallImageKey = healthImage;
        presence.smallImageText = healthText;
    }

    else
    {
        // Main Menu: display location only
        presence.state = nullptr;
        presence.smallImageKey = nullptr;
        presence.smallImageText = nullptr;
    }

    // Keep the timer running across location and health changes
    presence.startTimestamp = gameStartTimestamp;

    Discord_UpdatePresence(&presence);
}

DWORD WINAPI MainThread(LPVOID)
{
    // Give Silent Hill 3 a moment to finish starting.
    Sleep(2000);

    {
        std::lock_guard<std::mutex> lock(logMutex);

        sharedLog.open("SH3RichPresence.log", std::ios::out | std::ios::trunc);

        if (!sharedLog.is_open())
            return 0;
    }

    std::ofstream& log = sharedLog;

    WriteDiagnosticLog("SH3RichPresence ASI loaded successfully!");

    // Test Discord IPC connectivity
    DiagnoseDiscordIPC();

    InitializeDiscord();

    ULONGLONG discordInitTime = GetTickCount64();
    bool discordTimeoutLogged = false;

    WriteDiagnosticLog("Discord RPC initialization requested.");

    // Identify the loaded Discord RPC library
    HMODULE rpcModule = GetModuleHandleA("discord-rpc.dll");

    if (rpcModule)
    {
        char dllPath[MAX_PATH] = {};

        if (GetModuleFileNameA(rpcModule, dllPath, MAX_PATH))
        {
            WriteDiagnosticLog(
                std::string("[Discord RPC] Loaded DLL: ") + dllPath
            );
        }
        else
        {
            WriteDiagnosticLog("[Discord RPC] Failed to retrieve DLL path");
        }
    }
    else
    {
        WriteDiagnosticLog("[Discord RPC] DLL not found in loaded modules");
    }

    // Confirm which Discord application we're using
    WriteDiagnosticLog(
        std::string("[Discord RPC] Application ID: ") + DISCORD_APP_ID
    );

    // Get the base address of sh3.exe.
    uintptr_t baseAddress =
        reinterpret_cast<uintptr_t>(GetModuleHandle(nullptr));

    log << "sh3.exe base address: 0x"
        << std::hex << baseAddress
        << std::dec << std::endl;

    // Your existing Location Group offset.
    constexpr uintptr_t LOCATION_GROUP_OFFSET = 0x32D284;

    // Calculate the actual memory address.
    uintptr_t locationGroupAddress =
        baseAddress + LOCATION_GROUP_OFFSET;

    // Read the 4-byte integer directly from SH3's memory.
    int locationGroup =
        *reinterpret_cast<int*>(locationGroupAddress);

    log << "Location Group: "
        << locationGroup
        << std::endl;


    // Read Location ID
    constexpr uintptr_t LOCATION_ID_OFFSET = 0x7577E8;

    uintptr_t locationIdAddress =
        baseAddress + LOCATION_ID_OFFSET;

    // Read Heather's Health
    constexpr uintptr_t HEALTH_OFFSET = 0x498668;

    uintptr_t healthAddress =
        baseAddress + HEALTH_OFFSET;

    // Track previous values so we only log changes
    int previousGroup = -1;
    int previousId = -1;
    float previousHealth = -1.0f;
    uint32_t previousWeaponValue = UINT32_MAX;
    const char* lastValidWeapon = nullptr;

    while (true)
    {
        Discord_RunCallbacks();

        // Check whether Discord RPC connects within 15 seconds
        if (!discordReady &&
            !discordErrorReported &&
            !discordTimeoutLogged &&
            (GetTickCount64() - discordInitTime >= 15000ULL))
        {
            WriteDiagnosticLog(
                "[Discord RPC] WARNING: No READY or ERROR callback "
                "received within 15 seconds."
            );

            discordTimeoutLogged = true;
        }

        int currentGroup =
            *reinterpret_cast<int*>(locationGroupAddress);

        int currentId =
            *reinterpret_cast<int*>(locationIdAddress);

        float currentHealth =
            *reinterpret_cast<float*>(healthAddress);


        // Detect Heather's equipped weapon using three addresses
        uint32_t currentWeaponValue =
            DetectWeapon(baseAddress);

        const char* currentLocation =
            GetLocationName(currentGroup, currentId);

        bool isMainMenu =
            strcmp(currentLocation, "Main Menu") == 0;

        bool isTransition =
            strcmp(currentLocation, "Passing Through the Fog...") == 0;

        if (isMainMenu)
        {
            lastValidWeapon = nullptr;
        }


        const char* detectedWeapon = GetWeaponName(currentWeaponValue);
        const char* weaponName = nullptr;

        if (!isMainMenu && !isTransition)
        {
            // Retry if the three addresses did not agree
            if (!IsValidWeaponID(currentWeaponValue))
            {
                currentWeaponValue = DetectWeapon(baseAddress);
                detectedWeapon = GetWeaponName(currentWeaponValue);
            }

            // Cache the weapon when detection succeeds
            if (IsValidWeaponID(currentWeaponValue))
            {
                lastValidWeapon = detectedWeapon;
                weaponName = detectedWeapon;
            }
            else
            {
                // Keep the last valid weapon
                weaponName = lastValidWeapon;
            }
        }



if (currentHealth != previousHealth)
{
    log << "Health changed: "
        << std::fixed
        << std::setprecision(1)
        << currentHealth
        << "%"
        << std::endl;

    log.flush();

    UpdateDiscordPresence(
        GetLocationName(currentGroup, currentId),
        currentHealth,
        weaponName
    );

    previousHealth = currentHealth;
}

        if (currentGroup != previousGroup || currentId != previousId)
        {
            const char* locationName =
                GetLocationName(currentGroup, currentId);

            log << "Location changed: "
                << locationName
                << " ("
                << currentGroup
                << ", "
                << currentId
                << ")"
                << " | Health: "
                << std::fixed
                << std::setprecision(1)
                << currentHealth
                << "%"
                << std::endl;

            log.flush();

            UpdateDiscordPresence(locationName, currentHealth, weaponName);

            previousGroup = currentGroup;
            previousId = currentId;
        }

        // Update Discord when Heather changes weapons
        if (currentWeaponValue != previousWeaponValue)
        {
            if (IsValidWeaponID(currentWeaponValue))
            {
                log << "Weapon detected: "
                    << detectedWeapon
                    << " (" << currentWeaponValue << ")"
                    << std::endl;
            }
            else
            {
                log << "Weapon detection: No agreement"
                    << std::endl;
            }

            // Log all three weapon memory addresses
            for (int i = 0; i < 3; i++)
            {
                uint32_t rawValue = UINT32_MAX;

                log << "  [Weapon Address " << (i + 1) << "] ";

                if (ReadWeaponByte(
                    baseAddress + WEAPON_OFFSETS[i], rawValue))
                {
                    log << rawValue;
                }
                else
                {
                    log << "Unreadable";
                }

                log << std::endl;
            }

            log << "  Displayed weapon: "
                << (weaponName ? weaponName : "Hidden")
                << std::endl;

            log.flush();

            UpdateDiscordPresence(
                GetLocationName(currentGroup, currentId),
                currentHealth,
                weaponName
            );

            previousWeaponValue = currentWeaponValue;
        }
        Sleep(1000);
    }


    

    return 0;
}

BOOL APIENTRY DllMain(
    HMODULE hModule,
    DWORD reason,
    LPVOID lpReserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);

        HANDLE thread = CreateThread(
            nullptr,
            0,
            MainThread,
            nullptr,
            0,
            nullptr
        );

        if (thread)
            CloseHandle(thread);
    }

    return TRUE;
}