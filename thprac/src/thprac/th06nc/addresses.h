#pragma once
#include <cstdint>
// Original 1.03 defaults. Select the Steam build before installing any hooks.
// Both the bridge and module identify the complete EXE by SHA-256.
namespace THPrac::TH06NC::Rva {
struct SimulationLayout {
    uintptr_t GameInit = 0x3a9c0;
    uintptr_t GameUpdate = 0x3a210;
    uintptr_t PlayerUpdate = 0x68820;
    uintptr_t EnemyUpdate = 0x373b0;
    uintptr_t EclUpdate = 0x22060;
    uintptr_t FinalSpellRage = 0x35850;
    uintptr_t LoadAnm = 0x20b0;
    uintptr_t Misses = 0x4f1e60;
    uintptr_t BombsUsed = 0x4f1e64;
    uintptr_t Character = 0x4f1e80;
    uintptr_t Shot = 0x4f1e81;
    uintptr_t Stage = 0x4f1e84;
    uintptr_t Power = 0x4f1e88;
    uintptr_t Replay = 0x4f278c;
    uintptr_t DisplayScore = 0x4f2790;
    uintptr_t Score = 0x4f2798;
    uintptr_t Paused = 0x4f27b0;
    uintptr_t GameOver = 0x4f27b1;
    uintptr_t Practice = 0x4f27b4;
    uintptr_t SpellPractice = 0x4f27b5;
    uintptr_t StagePoint = 0x4f27ba;
    uintptr_t Point = 0x4f27bc;
    uintptr_t Difficulty = 0x4f27c0;
    uintptr_t StageGraze = 0x4ff0cc;
    uintptr_t Graze = 0x4ff0d0;
    uintptr_t Lives = 0x4ff0f0;
    uintptr_t Bombs = 0x4ff0f1;
    uintptr_t Extends = 0x4ff0f2;
    uintptr_t ReplayPath = 0x4ff164;
    uintptr_t Rank = 0x4ff27c;
    uintptr_t StageData = 0x509c08;
    uintptr_t PlayerInput = 0xa6ec60;
    uintptr_t PreviousPlayerInput = 0xa6ec64;
    uintptr_t RandomCount = 0xa6ec40;
    uintptr_t RandomSeed = 0xa6ec44;
    uintptr_t KeepBgm = 0xaa1e8c;
    uintptr_t TimelineFrame = 0xbadf4c;
    uintptr_t EclFile = 0xa6eb78;
    uintptr_t Gui = 0xa6ec08;
    uintptr_t Player = 0x4ff3a0;
};
inline SimulationLayout currentSimulation, replaySimulation10F;

inline uintptr_t MenuUpdate=0x479e0;
inline uintptr_t MenuTransition=0x4da80;
inline uintptr_t PlayBgm=0x7bc80;
inline uintptr_t StopSound=0xcce50;
inline uintptr_t PlaySound=0xc8110;
inline uintptr_t BgmHandle=0x50966c;
inline uintptr_t BgmLoop=0x50967d;
inline uintptr_t WriteFile=0x39610;
inline uintptr_t SupervisorUpdate=0x79c70;
inline uintptr_t ResultInit=0x73d50;
inline uintptr_t ExtendScores=0x3084c8;
inline uintptr_t NativeRanks=0x3084e0;
inline uintptr_t WaitFactor=0x30cd90;
inline uintptr_t ReplayManager=0xa6ec38;
inline uintptr_t InputRepeat=0xa6ec48;
inline uintptr_t Input=0xa6ec60;
inline uintptr_t PreviousInput=0xa6ec64;
inline uintptr_t NextState=0xc21d9c;
inline uintptr_t CurrentState=0xc21d98;
inline uintptr_t CounterFrequency=0xc220f8;
inline uintptr_t FramePeriod=0xc22100;
inline uintptr_t Fps=0xc22108;
inline uintptr_t HalfWait=0xc22118;
inline uintptr_t ResetFrameTimer=0xc22120;
// DXLib D3D11 display state, independently checked against 1.03's resize path.
inline uintptr_t CalcChain=0x3be80;
inline uintptr_t SetRenderTarget=0x2431b0;
inline uintptr_t ReleaseBackbuffer=0x2539c0;
inline uintptr_t SwapChain=0x8fe3b0;
inline uintptr_t SwapChainDesc=0x8fe3b8;
inline uintptr_t Output=0x8fe400;
inline uintptr_t Output1=0x8fe408;
inline uintptr_t Backbuffer=0x8fe468;
inline uintptr_t BackbufferDesc=0x8fe470;
inline uintptr_t BackbufferSource=0x8fe4a0;
inline uintptr_t BackbufferTarget=0x8fe4a8;
inline uintptr_t CachedRenderTargets=0x93df60;
inline uintptr_t AlternatePresent1=0x56cad4;
inline uintptr_t AlternatePresent2=0x56cad8;

// Steam build 25306795: recompiled code and relocated native globals.
inline void UseSteam25306795() {
    currentSimulation.GameInit=0x3c250;
    currentSimulation.GameUpdate=0x3baa0;
    currentSimulation.PlayerUpdate=0x69f30;
    currentSimulation.EnemyUpdate=0x38cd0;
    currentSimulation.EclUpdate=0x21f10;
    currentSimulation.FinalSpellRage=0x37170;
    MenuUpdate=0x49140;
    MenuTransition=0x4f1e0;
    PlayBgm=0x7d8d0;
    StopSound=0xceb30;
    PlaySound=0xc9df0;
    BgmHandle=0x5542bc;
    BgmLoop=0x5542cd;
    WriteFile=0x3aea0;
    SupervisorUpdate=0x7b7f0;
    currentSimulation.LoadAnm=0x2440;
    ResultInit=0x75420;
    ExtendScores=0x34e0c8;
    NativeRanks=0x34e0e0;
    WaitFactor=0x352a80;
    currentSimulation.Misses=0x53cab0;
    currentSimulation.BombsUsed=0x53cab4;
    currentSimulation.Character=0x53cad0;
    currentSimulation.Shot=0x53cad1;
    currentSimulation.Stage=0x53cad4;
    currentSimulation.Power=0x53cad8;
    currentSimulation.Replay=0x53d3dc;
    currentSimulation.DisplayScore=0x53d3e0;
    currentSimulation.Score=0x53d3e8;
    currentSimulation.Paused=0x53d400;
    currentSimulation.GameOver=0x53d401;
    currentSimulation.Practice=0x53d404;
    currentSimulation.SpellPractice=0x53d405;
    currentSimulation.StagePoint=0x53d40a;
    currentSimulation.Point=0x53d40c;
    currentSimulation.Difficulty=0x53d410;
    currentSimulation.StageGraze=0x549d1c;
    currentSimulation.Graze=0x549d20;
    currentSimulation.Lives=0x549d40;
    currentSimulation.Bombs=0x549d41;
    currentSimulation.Extends=0x549d42;
    currentSimulation.ReplayPath=0x549db4;
    currentSimulation.Rank=0x549ecc;
    currentSimulation.StageData=0x554858;
    ReplayManager=0xabae58;
    currentSimulation.RandomCount=0xabae60;
    currentSimulation.RandomSeed=0xabae64;
    InputRepeat=0xabae68;
    Input=0xabae80;
    PreviousInput=0xabae84;
    currentSimulation.PlayerInput=Input;
    currentSimulation.PreviousPlayerInput=PreviousInput;
    currentSimulation.KeepBgm=0xaee0ac;
    currentSimulation.TimelineFrame=0xbfa16c;
    NextState=0xc6dfbc;
    CurrentState=0xc6dfb8;
    CounterFrequency=0xc6e318;
    FramePeriod=0xc6e320;
    Fps=0xc6e328;
    HalfWait=0xc6e338;
    ResetFrameTimer=0xc6e340;
    currentSimulation.EclFile=0xabad98;
    currentSimulation.Gui=0xabae28;
    currentSimulation.Player=0x549ff0;
    CalcChain=0x3d700;
    SetRenderTarget=0x245040;
    ReleaseBackbuffer=0x255630;
    SwapChain=0x949350;
    SwapChainDesc=0x949358;
    Output=0x9493a0;
    Output1=0x9493a8;
    Backbuffer=0x949408;
    BackbufferDesc=0x949410;
    BackbufferSource=0x949440;
    BackbufferTarget=0x949448;
    CachedRenderTargets=0x988f00;
    AlternatePresent1=0x5b7a74;
    AlternatePresent2=0x5b7a78;
}

// Build 27253772 keeps the menu in the host and has two gameplay modules.
// The host selects sim_v10F when playing recordings with native version 0x10f.
inline uintptr_t sessionDescriptor{};
inline constexpr uintptr_t ReplayDescriptor10F = 0x39e150;
inline bool UsesReplaySimulation10F(uintptr_t base) {
    return sessionDescriptor &&
        *reinterpret_cast<const uintptr_t*>(base + sessionDescriptor) == base + ReplayDescriptor10F;
}

struct MenuLayout {
    uintptr_t timer = 0x9638, state = 0x168b0, practice = 0x168d1, spellPractice = 0x168d3;
    int confirmState = 0x18;
};
inline MenuLayout menu;
inline constexpr uintptr_t HostDifficulty = 0xc159d4, HostCharacter = 0xc159d8,
    HostShot = 0xc159dc, HostStage = 0xc159e0;

inline void SetSteam27253772GameManager(SimulationLayout& sim, uintptr_t manager) {
    sim.Misses = manager;
    sim.BombsUsed = manager + 0x4;
    sim.Character = manager + 0x20;
    sim.Shot = manager + 0x21;
    sim.Stage = manager + 0x24;
    sim.Power = manager + 0x28;
    sim.Replay = manager + 0x2a;
    sim.DisplayScore = manager + 0x30;
    sim.Score = manager + 0x38;
    sim.Paused = manager + 0x50;
    sim.GameOver = manager + 0x51;
    sim.Practice = manager + 0x54;
    sim.SpellPractice = manager + 0x55;
    sim.StagePoint = manager + 0x5a;
    sim.Point = manager + 0x5c;
    sim.Difficulty = manager + 0x60;
    sim.StageGraze = manager + 0x6c;
    sim.Graze = manager + 0x70;
    sim.Lives = manager + 0x8c;
    sim.Bombs = manager + 0x8d;
    sim.Extends = manager + 0x8e;
    sim.ReplayPath = manager + 0x8f;
    sim.Rank = manager + 0x1a8;
}

inline void UseSteam27253772() {
    sessionDescriptor = 0xf782d8;
    menu = {0x9db8, 0x174c4, 0x174f1, 0x174f3, 0x19};
    MenuUpdate = 0x2bff0;
    MenuTransition = 0x324a0;
    PlayBgm = 0x5dad0;
    StopSound = 0x119bc0;
    PlaySound = 0x114e80;
    BgmHandle = 0x48db8c;
    BgmLoop = 0x48db9d;
    WriteFile = 0x1f880;
    SupervisorUpdate = 0x5ae50;
    ResultInit = 0x56960;
    ExtendScores = 0x39db88;
    NativeRanks = 0x39dba0;
    WaitFactor = 0x3a4378;
    ReplayManager = 0xc15b20;
    InputRepeat = 0xc15b28;
    Input = 0xc15b40;
    PreviousInput = 0xc15b44;
    NextState = 0x48e1a0;
    CurrentState = 0x48e19c;
    CounterFrequency = 0xf78308;
    FramePeriod = 0xf78310;
    Fps = 0xf78318;
    HalfWait = 0xf78328;
    ResetFrameTimer = 0xf78330;
    CalcChain = 0x26730;
    SetRenderTarget = 0x294d60;
    ReleaseBackbuffer = 0x2a5b30;
    SwapChain = 0xaec2c0;
    SwapChainDesc = 0xaec2c8;
    Output = 0xaec320;
    Output1 = 0xaec328;
    Backbuffer = 0xaec388;
    BackbufferDesc = 0xaec390;
    BackbufferSource = 0xaec3c0;
    BackbufferTarget = 0xaec3c8;
    CachedRenderTargets = 0xb2ce78;
    AlternatePresent1 = 0x7116f4;
    AlternatePresent2 = 0x7116f8;

    SetSteam27253772GameManager(currentSimulation, 0x48f2f0);
    currentSimulation.GameInit = 0x767c0;
    currentSimulation.GameUpdate = 0x75cd0;
    currentSimulation.PlayerUpdate = 0x846d0;
    currentSimulation.EnemyUpdate = 0x81020;
    currentSimulation.EclUpdate = 0x87d80;
    currentSimulation.FinalSpellRage = 0x99ce0;
    currentSimulation.LoadAnm = 0x70a40;
    currentSimulation.StageData = 0x48f0f8;
    currentSimulation.PlayerInput = 0xc15c88;
    currentSimulation.PreviousPlayerInput = 0xc15c8c;
    currentSimulation.RandomCount = 0xc15c80;
    currentSimulation.RandomSeed = 0xc15c84;
    currentSimulation.KeepBgm = 0xc455bf;
    currentSimulation.TimelineFrame = 0xd5365c;
    currentSimulation.EclFile = 0xc15d00;
    currentSimulation.Gui = 0xc15cd8;
    currentSimulation.Player = 0x594840;

    SetSteam27253772GameManager(replaySimulation10F, 0x59ee60);
    replaySimulation10F.GameInit = 0xa2360;
    replaySimulation10F.GameUpdate = 0xa1a40;
    replaySimulation10F.PlayerUpdate = 0xae310;
    replaySimulation10F.EnemyUpdate = 0xac040;
    replaySimulation10F.EclUpdate = 0xb0950;
    replaySimulation10F.FinalSpellRage = 0xc42c0;
    replaySimulation10F.LoadAnm = 0x9c9f0;
    replaySimulation10F.StageData = 0x59ec68;
    replaySimulation10F.PlayerInput = 0xc15e88;
    replaySimulation10F.PreviousPlayerInput = 0xc15e8c;
    replaySimulation10F.RandomCount = 0xc15e80;
    replaySimulation10F.RandomSeed = 0xc15e84;
    replaySimulation10F.KeepBgm = 0xddfa9f;
    replaySimulation10F.TimelineFrame = 0xeebbcc;
    replaySimulation10F.EclFile = 0xc15f00;
    replaySimulation10F.Gui = 0xc15ed8;
    replaySimulation10F.Player = 0x6a4330;
}
}
