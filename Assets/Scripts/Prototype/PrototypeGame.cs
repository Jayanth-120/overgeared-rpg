using System;
using System.Collections.Generic;
using UnityEngine;

namespace OvergearedPrototype
{
    public enum ItemRarity { Common, Rare, Epic, Legendary, Mythic }

    [Serializable]
    public sealed class WeaponItem
    {
        public string itemName;
        public ItemRarity rarity;
        public int damage;
        public int enhancement;
    }

    [Serializable]
    public sealed class PlayerSave
    {
        public int level = 1;
        public int xp;
        public int gold;
        public int stones;
        public int weaponDamage = 12;
        public int enhancement;
        public float logoutX;
        public float logoutY;
        public float logoutZ;
        public bool hasLogoutPoint;
    }

    public sealed class RpgGame : MonoBehaviour
    {
        public static RpgGame Instance { get; private set; }
        public PlayerSave Save { get; private set; }
        public string Status { get; private set; } = "Defeat the dungeon guardian.";
        public event Action Changed;

        string SavePath => System.IO.Path.Combine(Application.persistentDataPath, "player-save.json");

        void Awake()
        {
            if (Instance != null && Instance != this) { Destroy(gameObject); return; }
            Instance = this;
            Save = Load();
        }

        PlayerSave Load()
        {
            try { return System.IO.File.Exists(SavePath) ? JsonUtility.FromJson<PlayerSave>(System.IO.File.ReadAllText(SavePath)) ?? new PlayerSave() : new PlayerSave(); }
            catch (Exception e) { Debug.LogWarning($"Save load failed: {e.Message}"); return new PlayerSave(); }
        }

        public void SaveNow()
        {
            try { System.IO.File.WriteAllText(SavePath, JsonUtility.ToJson(Save, true)); }
            catch (Exception e) { Debug.LogError($"Save failed: {e.Message}"); }
        }

        public void SetLogoutPoint(Vector3 position)
        {
            Save.logoutX = position.x; Save.logoutY = position.y; Save.logoutZ = position.z;
            Save.hasLogoutPoint = true; SaveNow();
            Status = "Logout point saved."; Changed?.Invoke();
        }

        public void GainXP(int amount)
        {
            Save.xp += Mathf.Max(0, amount);
            int gained = 0;
            while (Save.xp >= XpForNextLevel(Save.level))
            {
                Save.xp -= XpForNextLevel(Save.level);
                Save.level++; gained++;
            }
            Status = gained > 0 ? $"Level up! You reached level {Save.level}." : $"Gained {amount} XP.";
            SaveNow(); Changed?.Invoke();
        }

        public int XpForNextLevel(int level) => 100 + (Mathf.Max(1, level) - 1) * 25;

        public void BossDefeated(Vector3 dropPosition)
        {
            Save.gold += 75; Save.stones += 1;
            GainXP(80);
            var roll = UnityEngine.Random.Range(0, 100);
            ItemRarity rarity = roll < 2 ? ItemRarity.Mythic : roll < 10 ? ItemRarity.Legendary : roll < 30 ? ItemRarity.Epic : roll < 65 ? ItemRarity.Rare : ItemRarity.Common;
            int baseDamage = UnityEngine.Random.Range(10, 18) + (int)rarity * 5;
            var item = new WeaponItem { itemName = $"{rarity} Dungeon Blade", rarity = rarity, damage = baseDamage, enhancement = 0 };
            LootPickup.Spawn(dropPosition, item);
            Status = $"Guardian defeated! {rarity} blade dropped; +75 gold, +1 stone.";
            SaveNow(); Changed?.Invoke();
        }

        public bool Enhance()
        {
            if (Save.stones < 1) { Status = "Need an enhancement stone."; Changed?.Invoke(); return false; }
            Save.stones--;
            int chance = Mathf.Max(20, 90 - Save.enhancement * 7);
            if (UnityEngine.Random.Range(0, 100) < chance)
            {
                Save.enhancement++;
                Save.weaponDamage += 4 + Save.enhancement;
                Status = $"Enhancement succeeded: +{Save.enhancement}!";
            }
            else Status = "Enhancement failed; the stone was consumed, weapon retained.";
            SaveNow(); Changed?.Invoke(); return true;
        }

        public void Die(PlayerAvatar player)
        {
            Save.xp = Mathf.Max(0, Save.xp - Mathf.Max(1, XpForNextLevel(Save.level) / 10));
            Status = "Defeated: XP penalty applied. Choose a respawn point.";
            SaveNow(); Changed?.Invoke();
            player.ShowRespawnChoice();
        }

        public void SetStatus(string text) { Status = text; Changed?.Invoke(); }
    }

    public sealed class PlayerAvatar : MonoBehaviour
    {
        public float moveSpeed = 6f;
        public float attackRange = 2.6f;
        public int maxHealth = 100;
        public int health = 100;
        public Transform companion;
        Vector3 safePoint;
        bool choosingRespawn;
        public bool ChoosingRespawn => choosingRespawn;
        float attackReady;

        void Start()
        {
            safePoint = new Vector3(-9f, 0.6f, 0f);
            var save = RpgGame.Instance.Save;
            if (save.hasLogoutPoint)
            {
                choosingRespawn = true;
                RpgGame.Instance.SetStatus("Welcome back. Press R to return to your saved logout point, or stay at the safe point.");
            }
        }

        void Update()
        {
            if (choosingRespawn) return;
            float x = Input.GetAxisRaw("Horizontal"), z = Input.GetAxisRaw("Vertical");
            Vector3 input = Vector3.ClampMagnitude(new Vector3(x, 0f, z), 1f);
            transform.position += input * moveSpeed * Time.deltaTime;
            if (input.sqrMagnitude > 0.01f) transform.forward = input;
            if (Input.GetKeyDown(KeyCode.Space) || Input.GetMouseButtonDown(0)) Attack();
            if (Input.GetKeyDown(KeyCode.E)) RpgGame.Instance.SetLogoutPoint(transform.position);
            if (Input.GetKeyDown(KeyCode.R) && RpgGame.Instance.Save.hasLogoutPoint)
            {
                var s = RpgGame.Instance.Save;
                transform.position = new Vector3(s.logoutX, s.logoutY, s.logoutZ);
                RpgGame.Instance.SetStatus("Returned to your saved logout point.");
            }
            if (Input.GetKeyDown(KeyCode.H)) RpgGame.Instance.Enhance();
            if (Input.GetKeyDown(KeyCode.F)) RpgGame.Instance.Die(this);
        }

        void Attack()
        {
            if (Time.time < attackReady) return;
            attackReady = Time.time + 0.45f;
            var hits = Physics.OverlapSphere(transform.position + transform.forward * 1.1f, attackRange, ~0, QueryTriggerInteraction.Ignore);
            foreach (var hit in hits)
            {
                var boss = hit.GetComponentInParent<DungeonBoss>();
                if (boss != null) { boss.TakeHit(RpgGame.Instance.Save.weaponDamage); return; }
            }
            RpgGame.Instance.SetStatus("Swing! Move closer to the guardian.");
        }

        public void Damage(int amount)
        {
            health -= amount;
            if (health <= 0) { health = 1; RpgGame.Instance.Die(this); }
        }

        public void Heal(int amount) { health = Mathf.Min(maxHealth, health + amount); }
        public void ShowRespawnChoice() { choosingRespawn = true; }

        public void Respawn(bool useLogoutPoint)
        {
            var s = RpgGame.Instance.Save;
            transform.position = useLogoutPoint && s.hasLogoutPoint ? new Vector3(s.logoutX, s.logoutY, s.logoutZ) : safePoint;
            health = maxHealth; choosingRespawn = false;
            RpgGame.Instance.SetStatus(useLogoutPoint && s.hasLogoutPoint ? "Respawned at logout point." : "Respawned at the city safe point.");
        }

        void OnApplicationPause(bool paused) { if (paused) RpgGame.Instance?.SetLogoutPoint(transform.position); }
        void OnApplicationQuit() { if (RpgGame.Instance != null) RpgGame.Instance.SetLogoutPoint(transform.position); }
    }

    public sealed class DungeonBoss : MonoBehaviour
    {
        public int maxHealth = 220;
        public int damage = 8;
        public float attackCooldown = 1.5f;
        public float aggroRange = 7f;
        int health;
        float nextAttack;
        PlayerAvatar player;

        void Start() { health = maxHealth; player = FindObjectOfType<PlayerAvatar>(); }
        void Update()
        {
            if (player == null) return;
            float distance = Vector3.Distance(transform.position, player.transform.position);
            if (distance > aggroRange) return;
            transform.LookAt(new Vector3(player.transform.position.x, transform.position.y, player.transform.position.z));
            if (distance > 1.8f) transform.position = Vector3.MoveTowards(transform.position, player.transform.position, 1.7f * Time.deltaTime);
            else if (Time.time >= nextAttack) { nextAttack = Time.time + attackCooldown; player.Damage(damage); }
        }

        public void TakeHit(int amount)
        {
            health -= amount;
            RpgGame.Instance.SetStatus($"Guardian hit for {amount}. HP {Mathf.Max(0, health)}/{maxHealth}.");
            if (health <= 0) { RpgGame.Instance.BossDefeated(transform.position + Vector3.right * 1.3f); Destroy(gameObject); }
        }
    }

    public sealed class LootPickup : MonoBehaviour
    {
        WeaponItem item;
        public static void Spawn(Vector3 position, WeaponItem weapon)
        {
            var go = GameObject.CreatePrimitive(PrimitiveType.Sphere);
            go.name = "Dropped " + weapon.itemName;
            go.transform.position = position + Vector3.up * 0.5f;
            go.transform.localScale = Vector3.one * 0.65f;
            go.GetComponent<Renderer>().material.color = weapon.rarity switch
            {
                ItemRarity.Common => Color.gray, ItemRarity.Rare => Color.blue, ItemRarity.Epic => new Color(0.65f, 0.2f, 0.9f),
                ItemRarity.Legendary => new Color(1f, 0.55f, 0.08f), _ => Color.red
            };
            var pickup = go.AddComponent<LootPickup>(); pickup.item = weapon;
            var collider = go.GetComponent<SphereCollider>(); collider.isTrigger = true;
            go.AddComponent<Rigidbody>().isKinematic = true;
        }
        void OnTriggerEnter(Collider other)
        {
            if (!other.GetComponent<PlayerAvatar>()) return;
            var save = RpgGame.Instance.Save;
            save.weaponDamage = Mathf.Max(save.weaponDamage, item.damage);
            RpgGame.Instance.SetStatus($"Picked up {item.itemName}! Weapon damage is now {save.weaponDamage}.");
            RpgGame.Instance.SaveNow(); Destroy(gameObject);
        }
    }

    public sealed class CompanionSupport : MonoBehaviour
    {
        PlayerAvatar player;
        float nextHeal;
        void Start() { player = FindObjectOfType<PlayerAvatar>(); }
        void Update()
        {
            if (!player) return;
            Vector3 follow = player.transform.position - player.transform.right * 1.2f - player.transform.forward * 1.2f;
            transform.position = Vector3.Lerp(transform.position, follow, Time.deltaTime * 3f);
            if (player.health < player.maxHealth * 0.65f && Time.time > nextHeal)
            {
                player.Heal(25); nextHeal = Time.time + 9f;
                RpgGame.Instance.SetStatus("Your companion used a healing skill.");
            }
        }
    }

    public sealed class PrototypeHUD : MonoBehaviour
    {
        PlayerAvatar player;
        bool showRespawn;
        void Start() { player = FindObjectOfType<PlayerAvatar>(); }
        void OnGUI()
        {
            if (RpgGame.Instance == null || player == null) return;
            GUI.Box(new Rect(12, 12, 330, 178), "DUNGEON FRONTIER");
            var s = RpgGame.Instance.Save;
            GUI.Label(new Rect(26, 40, 300, 22), $"Lv {s.level}   XP {s.xp}/{RpgGame.Instance.XpForNextLevel(s.level)}   HP {player.health}/{player.maxHealth}");
            GUI.Label(new Rect(26, 64, 300, 22), $"Weapon DMG {s.weaponDamage}  +{s.enhancement}   Stones {s.stones}   Gold {s.gold}");
            GUI.Label(new Rect(26, 92, 305, 42), RpgGame.Instance.Status);
            GUI.Label(new Rect(26, 142, 310, 38), "Move WASD/Arrows • Attack Space/Click • Save point E • Return R • Enhance H");
            if (player.ChoosingRespawn)
            {
                GUI.Box(new Rect(Screen.width / 2f - 155, Screen.height / 2f - 62, 310, 125), "Choose respawn point");
                if (s.hasLogoutPoint && GUI.Button(new Rect(Screen.width / 2f - 135, Screen.height / 2f - 25, 270, 34), "Saved logout point")) player.Respawn(true);
                if (GUI.Button(new Rect(Screen.width / 2f - 135, Screen.height / 2f + 18, 270, 34), "City safe point")) player.Respawn(false);
            }
        }
    }

    public sealed class PrototypeWorld : MonoBehaviour
    {
        static Material Mat(Color c) { var m = new Material(Shader.Find("Universal Render Pipeline/Lit") ?? Shader.Find("Standard")); m.color = c; return m; }
        static GameObject Box(string name, Vector3 pos, Vector3 scale, Color color)
        {
            var go = GameObject.CreatePrimitive(PrimitiveType.Cube); go.name = name; go.transform.position = pos; go.transform.localScale = scale; go.GetComponent<Renderer>().material = Mat(color); return go;
        }
        void Start()
        {
            if (!FindObjectOfType<RpgGame>()) new GameObject("Game Systems").AddComponent<RpgGame>();
            RenderSettings.ambientLight = new Color(.55f,.58f,.65f);
            Box("Ground", new Vector3(0,-.25f,0), new Vector3(34,.5f,24), new Color(.22f,.28f,.22f));
            // City plaza and simple city walls/buildings
            Box("City plaza", new Vector3(-9,.05f,0), new Vector3(10,.2f,10), new Color(.55f,.5f,.4f));
            for (int i=0;i<5;i++) { Box("City building", new Vector3(-14+i*2.4f,1.3f,6.3f), new Vector3(2,2.6f,2), new Color(.45f,.37f,.3f)); Box("Dungeon wall", new Vector3(8,1.4f,-8+i*3.5f), new Vector3(2.5f,2.8f,.7f), new Color(.28f,.3f,.34f)); }
            Box("Dungeon floor", new Vector3(8,.05f,0), new Vector3(14,.2f,12), new Color(.25f,.27f,.31f));
            Box("Arena marker", new Vector3(8,.17f,0), new Vector3(7,.08f,7), new Color(.35f,.2f,.2f));
            var playerGo = GameObject.CreatePrimitive(PrimitiveType.Capsule); playerGo.name="Player"; playerGo.transform.position=new Vector3(-9,.8f,0); playerGo.GetComponent<Renderer>().material=Mat(new Color(.2f,.65f,1f)); playerGo.AddComponent<PlayerAvatar>();
            var bossGo=GameObject.CreatePrimitive(PrimitiveType.Capsule); bossGo.name="Dungeon Guardian"; bossGo.transform.position=new Vector3(10,.9f,0); bossGo.transform.localScale=new Vector3(1.5f,1.8f,1.5f); bossGo.GetComponent<Renderer>().material=Mat(new Color(.75f,.14f,.17f)); bossGo.AddComponent<DungeonBoss>();
            var companion=GameObject.CreatePrimitive(PrimitiveType.Sphere); companion.name="Support Companion"; companion.transform.position=new Vector3(-10,.8f,-1); companion.transform.localScale=Vector3.one*.65f; companion.GetComponent<Renderer>().material=Mat(new Color(.2f,1f,.7f)); companion.AddComponent<CompanionSupport>();
            var lightGo=new GameObject("Sun"); var sun=lightGo.AddComponent<Light>(); sun.type=LightType.Directional; sun.intensity=1.15f; lightGo.transform.rotation=Quaternion.Euler(50,-30,0);
            var cameraGo=new GameObject("Main Camera"); cameraGo.tag="MainCamera"; var cam=cameraGo.AddComponent<Camera>(); cam.fieldOfView=55; cameraGo.AddComponent<AudioListener>();
            var follow=cameraGo.AddComponent<CameraFollow>(); follow.target=playerGo.transform;
            var hud=new GameObject("HUD"); hud.AddComponent<PrototypeHUD>();
        }
    }

    public sealed class CameraFollow : MonoBehaviour
    {
        public Transform target;
        void LateUpdate() { if (!target) return; var desired=target.position+new Vector3(0,10,-9); transform.position=Vector3.Lerp(transform.position,desired,Time.deltaTime*5f); transform.LookAt(target.position+Vector3.up); }
    }
}
