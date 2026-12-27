# 코드 구조 (UE 5.9, C++)

로직은 C++ 부모 클래스에 있고, 블루프린트는 에셋 지정·수치·컴포넌트 배치를 맡는다.
블루프린트의 이름, 경로, 상속 관계는 5.7 버전과 같다.

| 블루프린트 | C++ 부모 | 역할 |
|---|---|---|
| BP_ThirdPersonCharacter | Player/SoulPlayerCharacter | 이동, 피격, 사망, 회복, 무기 장착 |
| BP_ThirdPersonPlayerController | Player/SoulPlayerController | 입력 매핑, 터치 UI |
| BPC_Combat | Components/SoulCombatComponent | 락온, 콤보, 검 판정, 구르기 |
| BPC_Stats | Components/SoulStatsComponent | 체력, 스태미나, 게이지 |
| BP_Enemy | AI/SoulEnemy | 적 공격, 판정, 피격, 사망 |
| BP_Enemy_Boss | (BP_Enemy 상속) + AI/SoulBossComponent | 보스 체력바, 포효, 보스 판정 위치 |
| BP_AI_Enemy, BP_AI_Enemy_Boss | AI/SoulAIController | 비헤이비어 트리 실행, 플레이어 감지 |
| Task_SwordAttack, Task_BigAttack | AI/Tasks/BTTask_SoulAttack | 공격 후 애니메이션 길이만큼 대기 |
| Task_ChaseTarget | AI/Tasks/BTTask_SoulChaseTarget | 타겟 추격 |
| ABP_Enemy, ABP_Grux | Animation/SoulEnemyAnimInstance | Speed, Direction 계산 |
| AN_* | Animation/SoulAnimNotifies | 검 판정 구간, 내려찍기, 카메라 흔들림 |
| BP_WeaponPickable, BP_DA_Weapon | Items/ | 무기 줍기, 무기 데이터 |
| WBP_HUD, WBP_MainStats, WBP_InventorySlots, WBP_(Boss_)EnemyHealth | UI/SoulWidgets | 위젯 바인딩 |

인터페이스: BPI_Damage → SoulDamageInterface, BPI_Enemy → SoulEnemyInterface, BPI_Interact → SoulInteractInterface

## 주의
- C++는 블루프린트의 컴포넌트를 이름으로 찾는다 (`Start Sword Trace Pos`, `Sword`, `Widget`, `TriggerArea` 등). 이름을 바꾸면 LogSoulLike 경고가 나온다.
- `Config/DefaultEngine.ini`의 `[CoreRedirects]`는 예전 변수 이름으로 저장된 레벨·에셋 값을 읽는 데 필요하므로 지우지 않는다.
- 터치 입력(BPI_TouchInterface)은 BP_ThirdPersonCharacter의 이벤트 그래프에 남아 있다.

## 테스트
    UnrealEditor-Cmd SoulLike.uproject -game -nullrhi -unattended -UseFixedTimeStep -FPS=60 -ExecCmds="Automation RunTests SoulLike; Quit"
