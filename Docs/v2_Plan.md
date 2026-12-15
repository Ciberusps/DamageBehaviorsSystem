# DamageBehaviorsSystem v2 Plan

База: текущий runtime покрыт automation-тестами (`DamageBehaviorsSystem`, 21/21 на UE 5.8). Каждый этап меняет тесты вместе с кодом и не считается законченным, пока набор зелёный. Editor preview в тестах не участвует — его переписываем на этапе 3.

Плагин — git (`Plugins/DamageBehaviorsSystem`). Контент Godreaper (монтажи, BP, evaluators) — Perforce.

## Этапы

1. **Теги вместо Name** — идентификация behavior и hit-registrator только тегами.
2. **Sources** — кто хранит список, как резолвить актор, как найти DBC.
3. **Debug** — GameplayDebugger + полная перепись editor preview.

Не смешивать этапы: этап 2 сознательно оставляет `SourceName` строкой, пока не заменит его тегом в своей миграции.

> **Решение от 2026-11-30: обратная совместимость вместо миграции.** Инвентарь ([LegacyMigrationInventory.md](LegacyMigrationInventory.md)) показал, что ручной перевод контента слишком большой. Поэтому `Name`/`Description` и строковые source остаются **deprecated, но рабочими**: новые пути на тегах добавляются рядом, старые строковые API, поля, settings и BP evaluator не удаляются. Пункты ниже про «удалить после контент-пасса» отложены на неопределённый срок и делаются только отдельным решением владельца.

---

## Тег-конвенция

Все нативные теги плагина — под префиксом `DamageBehaviors.`. Это уже существующий namespace (`DamageBehaviors.Default`); не переименовывать в `DamageBehaviorsSystem.*`.

Плагин владеет **префиксами**, конкретные листья — проект:

| Префикс | Кто заполняет | Примеры |
| --- | --- | --- |
| `DamageBehaviors.Default` | плагин | дефолтная атака, legacy `DmgBehDefault` |
| `DamageBehaviors.` (behavior identity) | проект | `DamageBehaviors.LightAttack`, … |
| `DamageBehaviors.HitBox.` | плагин задаёт дерево, проект — листья | `HitBox.Weapon`, `HitBox.Precise`, `HitBox.Body` |
| `DamageBehaviors.Source.` | плагин + проект, **этап 2** | `Source.ThisActor` (плагин); `Source.RightHandWeapon`, `Source.LeftHandWeapon` (проект) — листья совпадают со строковыми именами source один к одному |

Пикеры: `meta=(Categories="DamageBehaviors")` / `"DamageBehaviors.HitBox"` / `"DamageBehaviors.Source"`.

`HasTagExact` — по умолчанию. Иерархическое совпадение не использовать, пока явно не понадобится.

---

## Этап 1 — deprecate Name, всё на теги

### Как сейчас

Миграция уже начата, но строковый ID жив:

- `UDamageBehavior::Description` — бывший `Name` (CoreRedirect есть). Lookup, `operator==`, `TitleProperty`, `OnHitAnything` всё ещё читают строку.
- `UANS_InvokeDamageBehavior::Name` — fallback, если `Tag` невалиден. `DmgBehDefault` → `DamageBehaviors.Default` в `ApplyLegacyMigration`.
- `InvokeDamageBehavior` / `GetDamageBehavior` помечены `DeprecatedFunction`, но вызываются из ANS и тестов.
- Капсулы выбираются по `UActorComponent::GetName()` в `HitRegistratorsNames`. Имена хрупкие (`_GEN_VARIABLE` в preview), нет способа пометить PreciseHitbox отдельно от обычного.

Цель этапа: **behavior и capsule больше не имеют строкового идентификатора**. `SourceName` пока не трогаем.

### Behavior

- Единственный ID — `UDamageBehavior::Tags`. Хотя бы один валидный тег обязателен (валидатор в editor + warning в `Init`).
- `GetDamageBehaviorByTag` / `InvokeDamageBehaviorByTag` — единственный путь. Первое `HasTagExact`, как сейчас.
- Удалить после контент-пасса: `Description`, `ANS::Name`, `InvokeDamageBehavior(FString)`, `GetDamageBehavior(FString)`, fallback `DmgBehDefault` ↔ Default tag.
- `Comment` остаётся как свободный текст (в т.ч. имя атаки в BT). `TitleProperty` массива behaviors перевести на теги.
- `OnHitAnything`: убрать `FString DamageBehaviorName`, слать `FGameplayTagContainer` (или первый тег + контейнер, если BP-нодам нужен один тег).
- `operator==` — только по тегам.

`Description` не редиректить в `Comment`: часть ассетов держит там реальный ID (`DmgBehDefault` и имена атак). Сначала контент-пасс в Godreaper, потом удаление свойства.

### Hit registrator

Зачем теги на капсуле, а не имя компонента: одна и та же капсула может быть `HitBox.Weapon` + `HitBox.Precise`. Behavior включает «все weapon-капсулы источника»; `ProcessHit` / `CanBeAddedToHittedActors` дополнительно смотрят `Precise` и ветвятся (особый FX, игнор блока, отдельный damage). Имя компонента этого не выражает.

- `UCapsuleHitRegistrator::Tags` (`FGameplayTagContainer`, `Categories="DamageBehaviors.HitBox"`).
- `FDBSHitRegistratorsToActivateSource::HitRegistratorsNames` → `HitRegistratorTags`.
- Активация: капсула включается, если `Capsule->Tags.HasAnyExact(HitRegistratorTags)`. Пустой контейнер на behavior = не включать ничего (явнее, чем «все»).
- `GetHitRegistratorsNameOptions` / дропдаун имён компонента — заменить tag picker.
- Имена компонентов больше не контракт. В тестах матчить по тегу, не по `GetName()`.

`SourceName` в `FDBSHitRegistratorsToActivateSource` на этом этапе не менять.

### Подэтап 1.1 — подготовка и инвентаризация, без поломки совместимости

1. Составить **полный инвентарь непереведённых мест** до отключения legacy: проверить Blueprint-графы и вызовы строковых функций, чтение/запись полей и делегаты, instanced behaviors и унаследованные настройки BP, ANS в montage/animation assets, привязки registrators по именам, C++ и конфиги. Искать также дочерние классы notify и component. Для каждого места записать путь ассета, объект/узел или notify и текущие name/tag, категорию, статус и предлагаемый тег; неоднозначные соответствия отдельно пометить для решения владельцем.
2. Поиск строк в бинарных `.uasset` и Asset Registry использовать только для кандидатов: наличие строки не доказывает использование или отсутствие тега. Обойти загруженные объекты через Unreal Editor (включая вложенные notify, CDO, inheritance и Blueprint graphs), затем проверить подозрительные/нечитаемые случаи вручную. Отдельно указать ошибки загрузки, пропущенные каталоги и ограничения, не объявляя список полным при пробелах. **Инвентарь ещё не собран.**
3. Сделать старые поля `Description` / `ANS::Name` доступными только для чтения в редакторе и Blueprint, сохранив сериализованные значения, наследование и чтение runtime. Выбрать UE metadata/property flags, проверив на копиях BP и montage: readonly не должен сбросить старые данные или заблокировать работу текущих ассетов. Для уже имеющихся Blueprint setters предусмотреть совместимость и отметить необходимость ручной замены; если readonly их ломает, сначала обсудить безопасную последовательность с владельцем.
4. Строковые функции пометить deprecated с понятным сообщением и указанием tag-замены; `InvokeDamageBehavior` и `GetDamageBehavior` уже имеют `DeprecatedFunction`, проверить остальные строковые точки входа и Blueprint-узлы. Не удалять функции, поля, редиректы, делегаты и fallback, не менять очередность legacy- и tag-lookup в этом подэтапе.
5. Подготовить tag API и возможность настройки тегов вместо имён капсул параллельно со старым путём. При конфликте оба варианта имеют явно описанный и протестированный приоритет; проверить случаи, когда имена заданы, а теги уже есть. Оставить отображение старых имён доступным владельцу для ручной миграции.
6. Дополнить automation-тесты: старые ассеты/вызовы и fallback работают как прежде, tag-путь работает отдельно, данные после загрузки не исчезают; собрать editor target и прогнать весь набор. Обновить README с пометкой переходного режима. Не редактировать пользовательские Blueprint/монтажи автоматически.

**Результат 1.1:** совместимая версия и инвентарь для ручной работы. Подэтап не считается завершённым, пока не проверены неразобранные ассеты и не сообщены ограничения сканирования.

### Подэтап 1.2 — ручная миграция владельцем и последующая очистка

1. Владелец вручную переводит по инвентарю Blueprint-узлы, делегаты, behaviors, ANS и привязки капсул на теги, сверяя идентичность поведения. Для content Godreaper применяется Perforce; исполнитель заранее не меняет эти ассеты.
2. Повторить тот же обход и сформировать отчёт об остатках, включая неоткрытые ассеты. Прогнать automation и проверить репрезентативные игровые сценарии; не полагаться лишь на отсутствие строк в бинарных файлах.
3. **Только после подтверждения владельца, что миграция завершена**, отдельным изменением удалить legacy поля, строковые API, fallback и устаревшие тесты/редиректы лишь после проверки их необходимости. Удаление меняет контракт и формат ассетов — не делать его автоматически вслед за подэтапом 1.1.
4. Обновить документацию и тесты под tag-only контракт; повторно собрать и запустить весь набор.

### Этап 1 готов, когда

- После 1.1 существующий контент продолжает работать и у владельца есть проверенный список мест для перевода.
- После ручной миграции и подтверждённой очистки нет непроверенных legacy-потребителей, `Automation RunTests DamageBehaviorsSystem` проходит, контент открывается и основные сценарии работают.
- `SourceName` остаётся прежним до этапа 2.

---

## Этап 2 — Sources

> **Совместимый вариант этапа 2:** новые finder, интерфейс, preset и теги вводятся рядом со строками и существующими evaluator BP. Глобальные evaluators и настройки не удаляются, `bUseLegacyGlobalEvaluators` включён по умолчанию. Описанные ниже первоначальные предложения по удалению и массовому переводу отложены до отдельного решения. Интерфейсная функция называется `ResolveDamageBehaviorsComponent`, чтобы не конфликтовать с существующими методами проекта.
>
> `AdditionalSources` имеет приоритет над `SourcesPreset`, затем используются legacy evaluators. `ThisActor` доступен всегда. Новый `TargetSourceTags` при непустом значении заменяет выбор через прежний `TargetSources`; пустой список источников означает `ThisActor`. При закрытии перенаправленного окна используется исходный behavior, а не заново найденное оружие; окно на новое оружие автоматически не переносится. Снимок капсул обновляется при открытии нового окна через компонент, но не в середине активного окна. Editor preview остаётся legacy до этапа 3.
>
> Плагин объявляет `DamageBehaviors.Source.ThisActor`; Godreaper объявляет `DamageBehaviors.Source.RightHandWeapon` и `DamageBehaviors.Source.LeftHandWeapon` в `Config/Tags/DamageBehaviors.ini`. Если у legacy evaluator не задан явный `SourceTag`, зарегистрированный `DamageBehaviors.Source.<SourceName>` работает как алиас без изменений BP. Редакторский picker `Effective Source` показывает эффективный набор компонента; выбор меняет только идентификаторы текущей строки, сохраняя настройки капсул. Повторный `End` не направляется на новое оружие: запись о закрытии сохраняется до следующего успешного `Begin`.

### Исходное состояние до этапа 2

Две разные роли свалены в одно слово «source»:

1. **Куда слать Invoke** — актор с `UDamageBehaviorsComponent` (оружие в руке).
2. **Чьи капсулы включать** — снимок капсул на `Init` (`FDBSHitRegistratorsSource`).

Список evaluator-классов **глобальный** (`UDamageBehaviorsSystemSettings::DamageBehaviorsSourcesEvaluators`). Каждый компонент на BeginPlay делает `NewObject` evaluator’а. `ThisActor` зашит строкой `"ThisActor"`. Имена source’ов синкаются на каждый behavior из settings (`SyncSourcesFromSettings`). Снимок капсул на `Init` устаревает, если оружие экипировали позже. Invoke на чужой DBC форвардится только в его `ThisActor` — цепочка обрубается специально.

BP Godreaper: `DBS_SourceEvaluator_RightHandWeapon` / `LeftHandWeapon`.

### В чём спор

«Хранить на компоненте» и «отдавать через интерфейс» отвечают на **разные вопросы**. Их нельзя выбрать как альтернативы.

| Вопрос | Не сюда | Сюда |
| --- | --- | --- |
| Какие source’ы этот актор использует? | интерфейс (негде редактировать список, не шарится между BP) | **компонент + DataAsset** |
| Как из source получить актор? | компонент (иначе инвентарь/экипировка протекает в DBS) | **finder-класс, вызов через CDO, без `NewObject`** |
| Где лежит DBC, если не на этом акторе? | DataAsset / finder | **интерфейс как в NextActionTokens / NinjaInventory** |

Почему не «только интерфейс»: список — это данные. Враг без оружия должен просто стоять с пресетом «только ThisActor», а не имплементить `GetSources()`. Пресеты PlayerHands / Unarmed / DualWield — это DataAsset.

Почему не «только компонент»: RightHand знает инвентарь, не DBS. Редирект «DBC на контроллере / на pawn» — классический случай интерфейса (`GetTokensComponent` ищет компонент на self, override если он в другом месте).

### Рекомендация

Три сущности, три места.

#### 1. Интерфейс — где DBC

```cpp
UINTERFACE()
class UDamageBehaviorsInterface : public UInterface { ... };

class IDamageBehaviorsInterface
{
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
    UDamageBehaviorsComponent* GetDamageBehaviorsComponent() const;
    // default: FindComponentByClass на этом акторе
};
```

Аналог `INextActionTokensInterface::GetTokensComponent`. Переопределять только если компонент не на этом акторе. Invoke на source идёт через этот интерфейс, а не через голый `FindComponentByClass`.

#### 2. Finder — как получить актор source’а

```cpp
UCLASS(Abstract, Blueprintable)
class UDBSSourceFinder : public UObject
{
    UFUNCTION(BlueprintNativeEvent)
    AActor* FindSource(AActor* Owner) const;
};

// всегда CDO, никогда NewObject:
FinderClass.GetDefaultObject()->FindSource(Owner);
```

Плагин даёт `UDBSSourceFinder_ThisActor` (возвращает Owner). Godreaper даёт RightHand/LeftHand поверх инвентаря — те же BP, что сейчас evaluators, но без инстанцирования.

Замена `UDamageBehaviorsSourceEvaluator`. Старый класс удалить после редиректа.

#### 3. Компонент + DataAsset — какой набор source’ов включён

```cpp
UCLASS()
class UDBSSourcesDataAsset : public UDataAsset
{
    UPROPERTY(EditAnywhere, meta=(TitleProperty="SourceTag"))
    TArray<FDBSSourceDef> Sources;
};

USTRUCT()
struct FDBSSourceDef
{
    UPROPERTY(EditAnywhere, meta=(Categories="DamageBehaviors.Source"))
    FGameplayTag SourceTag;

    UPROPERTY(EditAnywhere)
    TSubclassOf<UDBSSourceFinder> Finder; // ThisActor можно не указывать — он всегда есть
};

UDamageBehaviorsComponent
{
    UPROPERTY(EditAnywhere)
    TObjectPtr<UDBSSourcesDataAsset> SourcesPreset; // опционально

    UPROPERTY(EditAnywhere)
    TArray<FDBSSourceDef> AdditionalSources; // оверрайд / добавки на этом BP
};
```

Эффективный набор = `ThisActor` (всегда) ∪ preset ∪ additional. Дубликаты по тегу: additional побеждает.

Глобальный список evaluator’ов в settings убрать. Behavior больше не синкает свои source-строки из settings: `HitRegistratorsToActivateBySource` ключуется тегом source, пикер показывает эффективный набор компонента.

`ANS.TargetSources`: `TMap<FGameplayTag, bool>` (или массив включённых тегов). Пустой список → `Source.ThisActor`, как сейчас пустой → `"ThisActor"`.

### Снимок капсул

Сейчас капсулы собираются в `Init` и живут до конца. После этапа 1 капсулы ищутся по тегу — можно резолвить **в момент Invoke/MakeActive**, а не кешировать навсегда. Минимум этапа 2: резолвить source-актор на каждый Invoke (оружие могло смениться). Капсулы на этом акторе — `GetComponents` + tag filter. Если это окажется дорого, кеш с инвалидацией на смену экипировки, не на BeginPlay.

### Редирект попадания

Отдельный интерфейс, не путать с `IDamageBehaviorsInterface`:

«Урон уходит в другой actor/component, любой, кто имплементит интерфейс». Это развитие `GetHitTarget`, не поиск source’а.

Делать **после** source-рефакторинга, тем же этапом только если не раздувает дифф. Контракт: объект попадания отвечает «кто получает hit» (актор, компонент, что угодно с интерфейсом). Дефолт — как сейчас, верхний attached actor.

`bAutoHandleDamage` сейчас ничего не наносит (подписка без условия, `ProcessHit` только noise). Не чинить «заодно» — отдельная задача после этапов 1–2.

### Этап 2 — критерии приёмки совместимого варианта

- Без объявленных источников и с выключенным legacy-реестром доступен только `ThisActor`. Если реестр включён, старые глобальные evaluators и их экземпляры остаются рабочими.
- Новые `FinderClass` и адаптер `LegacyEvaluatorClass` разрешают актор через CDO; редакторский picker строит тот же набор идентификаторов без разрешения акторов и создания экземпляров evaluator.
- Строковые селекторы и `TargetSources` продолжают работать. Проектные теги рук адресуют те же legacy evaluators без переписывания Blueprint.
- При swap закрывается исходное окно. Повторный End не затрагивает новое оружие; следующий Begin использует текущую экипировку и обновляет набор капсул.
- Весь automation-набор `DamageBehaviorsSystem` проходит. Очистка settings/evaluators и миграция Blueprint, монтажей и пресетов в этот этап не входят.

---

## Этап 3 — Debug

Preview сознательно не покрывали тестами — его нужно переписать, а не фиксировать.

### Runtime — GameplayDebugger

Категория `DamageBehaviors` (исходная заметка «GameplayDebugCategory»):

- активные behavior (теги, payload type, HitActors count);
- эффективные source’ы и что finder вернул;
- капсулы: теги, enabled, last hit;
- последнее `OnInvokeEnd`.

Не зависит от editor preview. Можно делать даже параллельно с этапом 2, если не пересекается по API.

### Editor preview — перепись

Сейчас логика размазана: ANS в preview-world читает DebugActors, сам ходит в DBC CDO, плюс `DBSPreviewDebugBridge` → `DBSEditorPreviewDrawer`. Известные дыры (не чинить точечно):

- toolbar пишет `CurrentDebugActorsForPreview`, ANS читает `DefaultDebugActorsForPreview`;
- несколько капсул одного source затирают друг друга в map по `SourceName`;
- `DebugActor.IsValid()` не проверяет DBC → потенциальный crash;
- drawer игнорирует промежуточный attach transform и scale;
- debug settings живут в runtime `UDamageBehaviorsSystemSettings`.

Целевое:

- ANS в preview **ничего не рисует и не спавнит**. Только шлёт «окно открыто/закрыто, вот tag behavior и source tags» в editor-модуль.
- Весь spawn/draw/socket/pause — `DBSEditor`.
- DebugActors вынести в **editor-only** settings (как в README TODO). Runtime settings: trace channel и всё.
- Пресеты debug-акторов: Sword+Shield / Axe+Shield, опционально по имени анимации.
- На паузе монтажного превью капсулы остаются (флаг `bPreserveDrawOnPause` должен означать это, а не «не чистить на End»).

### Этап 3 готов, когда

- Runtime-модуль не включает preview-спавн и не зависит от DebugActors.
- Капсулы видны в animation editor на play и на pause.
- Смена пресета в тулбаре сразу меняет рисуемые хитбоксы без Save as Defaults.

---

## Вне этапов 1–3

Не делать внутри трёх этапов, чтобы не размыть дифф:

- реальное auto-damage (`bAutoHandleDamage`);
- reference-count на общей капсуле (сейчас выключение одного behavior гасит капсулу для всех — зафиксировано тестом);
- `ByEntering` дедуп / `OnInvokeEnd` (тоже зафиксировано как текущий контракт);
- `WhileStandingInside`.

Если на этапе 1–2 контракт меняется намеренно — обновить тест под новый, не под старый characterization.

---

## Исходные заметки

- Test'ы с покрытием юзкейсов основных - сделать до любых фич
- GameplayDebugCategory
- Максимально утилизируется подход с интерфейсами как в других плагинах по типу "NinjaInventory", "NextActionTokens" итд
- идентификация теперь только по тегам. То есть хитарегистраторы обладают тегами. Source'ы, с которых мы берем, тоже обладают тегами
  - HitRegistrar нужны геймплей теги для того чтобы можно было их идентифицировать. Для чего это нужно? К примеру, вешаем на PreciseHitbox... Хитрегистратор.
  - Name у DamageBehavior'ов удаляем, был deprecated'нут
- Sources
  - вводится C++ native way взять source, это source finder class. Это на плюсах нативный способ без инстанцирования объекта найти source
  - теперь живут на DamageBehaviorComponent, т.е. объявляются на компоненте самом, возможно берутся через интерфейс но по дефолту берутся с компонента наверно
  - DBSSourcesDataAsset - способ шарить Source'ы между компонентами, чтобы не плодить их на каждом компоненте. Внутри DataAsset'а можно будет выбрать набор Source'ов, которые будут использоваться на компоненте. Source'ы возможность выбора набора через DataAsset и прямо на компоненте
- возможность редиректа демеджа в другой actor/actorcomponent любую хрень имплементящую интерфейс
- Debug - отрисовка хитбоксов в анимациях


Какая-то безсвязная херня ниже, не понятно как сюда попало:
- то есть и с этим к суть с этим судле потом так как и идентификатором то что добавлю это то что по нейму дыма шпи хета все в 2 удаляется потом следующее
- так то что это присоединяешься на на дороге допустим ничего не вешаю и если это присоединить допустим хитбокс то какие-то действия можем выполнить дополнительные к примеру навела меня на это годика 1 к теме это чего можем делать это к примеру если не по эти сайты бокс то тогда
