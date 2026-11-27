// Rajasthan: The Desert Underworld - AAA UI State Machine & Interactive Engine

class RajasthanGameUI {
    constructor() {
        this.currentScreen = 'screen-mainmenu';
        this.previousScreen = null;
        this.isPaused = false;
        this.phoneOpen = false;

        // Player & Gameplay State
        this.playerState = {
            health: 100,
            maxHealth: 100,
            armor: 75,
            maxArmor: 100,
            stamina: 90,
            maxStamina: 100,
            cash: 50000,
            wantedLevel: 0,
            activeWeapon: 'Desi Katta .315',
            clipAmmo: 8,
            reserveAmmo: 48,
            location: 'Jodhpur - Ghanta Ghar Bazaar',
            timeOfDay: '02:45 PM',
            inVehicle: false,
            vehicleSpeed: 0,
            vehicleFuel: 92,
            vehicleDamage: 10,
            playerWorldPos: { x: 400, y: 300 },
            playerHeading: 45
        };

        // Vehicles Database
        this.vehicles = [
            { id: 'Thar4x4', name: 'Mahindra Thar 4x4 Desert Edition', cat: 'Off-Road 4WD', speed: 165, accel: 8.2, handling: 8.5, armor: 95, price: 1800000, color: '#d97706' },
            { id: 'Bullet350', name: 'Royal Enfield Bullet 350 Classic', cat: 'Cruiser Motorcycle', speed: 135, accel: 9.5, handling: 9.0, armor: 65, price: 220000, color: '#27272a' },
            { id: 'ScorpioCartel', name: 'Scorpio Cartel Highway Interceptor', cat: 'Armored SUV', speed: 185, accel: 7.1, handling: 7.8, armor: 100, price: 2500000, color: '#09090b' },
            { id: 'Hayabusa', name: 'Suzuki Hayabusa Superbike', cat: 'Sport Motorcycle', speed: 299, accel: 3.2, handling: 9.8, armor: 50, price: 1900000, color: '#dc2626' }
        ];
        this.selectedVehIndex = 0;

        // Rajasthan Map Cities
        this.cities = [
            { id: 'Jodhpur', name: 'Jodhpur (Sun City)', x: 380, y: 320, desc: 'Blue city citadel, heart of desert weapon cartels.' },
            { id: 'Jaipur', name: 'Jaipur (Pink City)', x: 580, y: 220, desc: 'Bustling royal capital, corporate mafias and penthouses.' },
            { id: 'Jaisalmer', name: 'Jaisalmer (Golden Fort)', x: 180, y: 280, desc: 'Thar dunes border highway, contraband trade hub.' },
            { id: 'Udaipur', name: 'Udaipur (City of Lakes)', x: 390, y: 480, desc: 'Lakefront palaces, high-stakes undercover yacht auctions.' },
            { id: 'Bikaner', name: 'Bikaner (Red Sand Fortress)', x: 340, y: 160, desc: 'Trucking syndicate transport depots.' },
            { id: 'Kota', name: 'Kota (Chambal Ravines)', x: 620, y: 410, desc: 'Rugged ravines, bandit hideouts and industrial complexes.' },
            { id: 'Ajmer', name: 'Ajmer (Highway Junction)', x: 480, y: 290, desc: 'Central crossroads connecting all expressways.' },
            { id: 'Pushkar', name: 'Pushkar (Desert Oasis)', x: 460, y: 310, desc: 'Sacred lake, camel trading fairs and cartel espionage.' },
            { id: 'MountAbu', name: 'Mount Abu (Aravali Ridge)', x: 260, y: 530, desc: 'Mountain serpentine roads and alpine hideouts.' }
        ];

        // Settings
        this.settings = {
            graphicsPreset: 'High',
            targetFPS: '60',
            vsync: true,
            masterVolume: 100,
            sfxVolume: 90,
            musicVolume: 70,
            touchSensitivity: 1.0,
            virtualJoysticks: true,
            haptics: true
        };

        this.minimapZoom = 1.0;
        this.activeWaypoint = { x: 380, y: 320, label: 'Jodhpur Citadel' };
        this.rotationAngle = 0;
    }

    init() {
        this.loadSettings();
        this.bindEvents();
        this.initAtmosphereCanvas();
        this.initMinimapCanvas();
        this.initWorldmapCanvas();
        this.initGarageCanvas();
        this.updateHUDDisplay();
    }

    loadSettings() {
        try {
            const saved = localStorage.getItem('raj_underworld_settings');
            if (saved) {
                this.settings = Object.assign(this.settings, JSON.parse(saved));
            }
        } catch (e) {
            console.warn('Storage unavailable', e);
        }
    }

    saveSettings() {
        try {
            localStorage.setItem('raj_underworld_settings', JSON.stringify(this.settings));
            this.showNotification('SETTINGS SAVED', 'Display, audio and touch preferences written to device storage.');
            if (window.rajAudio) window.rajAudio.playSuccess();
        } catch (e) {
            console.warn('Failed to save settings', e);
        }
    }

    setScreen(screenId) {
        if (this.currentScreen === screenId) return;
        const oldScreen = document.getElementById(this.currentScreen);
        const newScreen = document.getElementById(screenId);

        if (oldScreen) oldScreen.classList.remove('active');
        if (newScreen) newScreen.classList.add('active');

        this.previousScreen = this.currentScreen;
        this.currentScreen = screenId;

        if (window.rajAudio) window.rajAudio.playTab();
    }

    startNewGame() {
        if (window.rajAudio) window.rajAudio.playClick();
        this.setScreen('screen-loading');
        
        let progress = 0;
        const fill = document.getElementById('loading-fill');
        const num = document.getElementById('loading-percent');
        const interval = setInterval(() => {
            progress += 12;
            if (fill) fill.style.width = Math.min(progress, 100) + '%';
            if (num) num.textContent = Math.min(progress, 100) + '%';

            if (progress >= 100) {
                clearInterval(interval);
                setTimeout(() => {
                    this.setScreen('screen-hud');
                    this.showNotification('WELCOME TO RAJASTHAN', 'Chapter 1: The Thar Syndicate is active. Watch your wanted heat.', 3);
                    if (window.rajAudio) window.rajAudio.playSuccess();
                }, 300);
            }
        }, 120);
    }

    showNotification(title, message, severity = 1) {
        const banner = document.getElementById('notification-banner');
        const titleEl = document.getElementById('notify-title');
        const msgEl = document.getElementById('notify-msg');
        if (!banner || !titleEl || !msgEl) return;

        titleEl.textContent = title;
        msgEl.textContent = message;
        banner.classList.add('active');

        if (window.navigator && window.navigator.vibrate) {
            window.navigator.vibrate(80);
        }

        setTimeout(() => {
            banner.classList.remove('active');
        }, 3800);
    }

    togglePause() {
        if (this.currentScreen === 'screen-pause') {
            this.setScreen('screen-hud');
            this.isPaused = false;
        } else if (this.currentScreen === 'screen-hud') {
            this.setScreen('screen-pause');
            this.isPaused = true;
        }
    }

    toggleSmartphone() {
        const phone = document.getElementById('smartphone-modal');
        if (!phone) return;
        this.phoneOpen = !this.phoneOpen;
        if (this.phoneOpen) {
            phone.classList.add('active');
            if (window.rajAudio) window.rajAudio.playTab();
        } else {
            phone.classList.remove('active');
            if (window.rajAudio) window.rajAudio.playClick();
        }
    }

    openPhoneApp(appName) {
        if (window.rajAudio) window.rajAudio.playClick();
        const content = document.getElementById('phone-app-view');
        const grid = document.getElementById('phone-home-grid');
        if (!content || !grid) return;

        grid.style.display = 'none';
        content.style.display = 'flex';

        if (appName === 'Hawala') {
            content.innerHTML = `
                <div style="padding:10px; text-align:center;">
                    <div style="font-size:0.8rem; color:#f59e0b; font-weight:800;">HAWALA CASH BROKER</div>
                    <div style="font-size:1.5rem; color:#4ade80; font-weight:900; margin:10px 0;">₹${this.playerState.cash.toLocaleString('en-IN')}</div>
                    <div style="display:flex; flex-direction:column; gap:8px;">
                        <button class="btn-primary" style="font-size:0.75rem; padding:8px;" onclick="window.rajUI.hawalaDeposit(25000)">+ Deposit ₹25,000</button>
                        <button class="btn-primary" style="font-size:0.75rem; padding:8px;" onclick="window.rajUI.hawalaWithdraw(10000)">- Launder ₹10,000</button>
                    </div>
                </div>
            `;
        } else if (appName === 'Contacts') {
            content.innerHTML = `
                <div style="display:flex; flex-direction:column; gap:8px; font-size:0.75rem;">
                    <div style="color:#f59e0b; font-weight:800;">UNDERWORLD ENCRYPTED DIRECTORY</div>
                    <div style="padding:8px; background:#18181b; border-radius:6px; cursor:pointer;" onclick="window.rajUI.callContact('Vikram Singhania')">📞 Vikram Singhania (Kingpin)</div>
                    <div style="padding:8px; background:#18181b; border-radius:6px; cursor:pointer;" onclick="window.rajUI.callContact('Ustad Saleem')">📞 Saleem (Mechanic & Garage)</div>
                    <div style="padding:8px; background:#18181b; border-radius:6px; cursor:pointer;" onclick="window.rajUI.callContact('Inspector Rathore')">📞 Inspector Rathore (Police Intel)</div>
                </div>
            `;
        } else if (appName === 'GPS') {
            content.innerHTML = `
                <div style="text-align:center; padding:12px;">
                    <div style="color:#f59e0b; font-weight:800;">DESERT SATELLITE GPS</div>
                    <p style="font-size:0.8rem; color:#9ca3af; margin:10px 0;">Waypoint synced: ${this.activeWaypoint.label}</p>
                    <button class="btn-primary" style="font-size:0.75rem; padding:8px;" onclick="window.rajUI.setScreen('screen-worldmap')">Open Full Rajasthan Map</button>
                </div>
            `;
        } else {
            content.innerHTML = `
                <div style="text-align:center; padding:16px;">
                    <div style="color:#f59e0b; font-weight:800;">${appName.toUpperCase()} APP</div>
                    <p style="font-size:0.8rem; color:#9ca3af; margin:10px 0;">Secure encrypted connection active.</p>
                </div>
            `;
        }
    }

    closePhoneApp() {
        const content = document.getElementById('phone-app-view');
        const grid = document.getElementById('phone-home-grid');
        if (content && grid) {
            content.style.display = 'none';
            grid.style.display = 'grid';
        }
        if (window.rajAudio) window.rajAudio.playClick();
    }

    callContact(name) {
        if (window.rajAudio) window.rajAudio.playSuccess();
        this.showNotification('SECURE CALL CONNECTED', `Dialing ${name} via satellite scrambler.`);
    }

    hawalaDeposit(amt) {
        this.playerState.cash += amt;
        this.updateHUDDisplay();
        this.openPhoneApp('Hawala');
        if (window.rajAudio) window.rajAudio.playSuccess();
        this.showNotification('HAWALA DEPOSIT', `₹${amt.toLocaleString('en-IN')} added to offshore account.`);
    }

    hawalaWithdraw(amt) {
        if (this.playerState.cash >= amt) {
            this.playerState.cash -= amt;
            this.updateHUDDisplay();
            this.openPhoneApp('Hawala');
            if (window.rajAudio) window.rajAudio.playClick();
            this.showNotification('HAWALA WITHDRAW', `₹${amt.toLocaleString('en-IN')} cleaned and disbursed.`);
        } else {
            if (window.rajAudio) window.rajAudio.playAlert();
            this.showNotification('TRANSACTION FAILED', 'Insufficient funds in hawala ledger.');
        }
    }

    triggerCrime() {
        this.playerState.wantedLevel = Math.min(5, this.playerState.wantedLevel + 1);
        this.updateHUDDisplay();
        if (window.rajAudio) window.rajAudio.playWantedSiren();
        this.showNotification('WANTED LEVEL INCREASED', `Police pursuit level: ${this.playerState.wantedLevel} Stars! Evade search perimeter.`, 4);
    }

    clearWanted() {
        this.playerState.wantedLevel = 0;
        this.updateHUDDisplay();
        this.showNotification('HEAT CLEARED', 'Police pursuit called off.');
        if (window.rajAudio) window.rajAudio.playSuccess();
    }

    fireWeapon() {
        if (this.playerState.clipAmmo > 0) {
            this.playerState.clipAmmo--;
            this.updateHUDDisplay();
            if (window.rajAudio) window.rajAudio.playAlert();
            if (window.navigator && window.navigator.vibrate) window.navigator.vibrate(40);
        } else {
            this.reloadWeapon();
        }
    }

    reloadWeapon() {
        if (this.playerState.reserveAmmo > 0) {
            const needed = 8 - this.playerState.clipAmmo;
            const toReload = Math.min(needed, this.playerState.reserveAmmo);
            this.playerState.clipAmmo += toReload;
            this.playerState.reserveAmmo -= toReload;
            this.updateHUDDisplay();
            if (window.rajAudio) window.rajAudio.playClick();
            this.showNotification('RELOADED', 'Fresh magazine chambered.');
        }
    }

    toggleVehicle() {
        this.playerState.inVehicle = !this.playerState.inVehicle;
        this.playerState.vehicleSpeed = this.playerState.inVehicle ? 85 : 0;
        const dash = document.getElementById('vehicle-dashboard');
        if (dash) dash.style.display = this.playerState.inVehicle ? 'flex' : 'none';
        this.updateHUDDisplay();
        if (window.rajAudio) window.rajAudio.playTab();
        this.showNotification(this.playerState.inVehicle ? 'ENTERED VEHICLE' : 'EXITED VEHICLE', 
            this.playerState.inVehicle ? 'Mahindra Thar 4x4 active. Ignition primed.' : 'On-foot traversal active.');
    }

    updateHUDDisplay() {
        const cashEl = document.getElementById('hud-cash');
        if (cashEl) cashEl.textContent = '₹' + this.playerState.cash.toLocaleString('en-IN');

        const ammoEl = document.getElementById('hud-ammo');
        if (ammoEl) ammoEl.textContent = `${this.playerState.clipAmmo} / ${this.playerState.reserveAmmo}`;

        const starsContainer = document.getElementById('hud-stars');
        if (starsContainer) {
            starsContainer.innerHTML = '';
            for (let i = 1; i <= 5; i++) {
                const span = document.createElement('span');
                span.textContent = '★';
                if (i <= this.playerState.wantedLevel) {
                    span.className = 'active-star';
                }
                starsContainer.appendChild(span);
            }
        }

        const speedEl = document.getElementById('hud-speed');
        if (speedEl) speedEl.textContent = Math.round(this.playerState.vehicleSpeed);
    }

    // Canvas 1: Background Atmospheric Dunes & Particle Sim
    initAtmosphereCanvas() {
        const canvas = document.getElementById('bg-canvas');
        if (!canvas) return;
        const ctx = canvas.getContext('2d');
        let width = canvas.width = window.innerWidth;
        let height = canvas.height = window.innerHeight;

        window.addEventListener('resize', () => {
            width = canvas.width = window.innerWidth;
            height = canvas.height = window.innerHeight;
        });

        const particles = [];
        for (let i = 0; i < 70; i++) {
            particles.push({
                x: Math.random() * width,
                y: Math.random() * height,
                vx: 0.3 + Math.random() * 0.8,
                vy: (Math.random() - 0.5) * 0.3,
                size: 1 + Math.random() * 2.5,
                alpha: 0.2 + Math.random() * 0.5
            });
        }

        const render = () => {
            ctx.clearRect(0, 0, width, height);

            // Draw Thar Night Sky Gradient
            const grad = ctx.createLinearGradient(0, 0, 0, height);
            grad.addColorStop(0, '#09080e');
            grad.addColorStop(0.6, '#18120c');
            grad.addColorStop(1, '#2c1a0c');
            ctx.fillStyle = grad;
            ctx.fillRect(0, 0, width, height);

            // Draw Mountain Silhouette
            ctx.fillStyle = '#0f0a06';
            ctx.beginPath();
            ctx.moveTo(0, height);
            ctx.lineTo(0, height * 0.72);
            ctx.quadraticCurveTo(width * 0.25, height * 0.58, width * 0.5, height * 0.75);
            ctx.quadraticCurveTo(width * 0.75, height * 0.62, width, height * 0.7);
            ctx.lineTo(width, height);
            ctx.closePath();
            ctx.fill();

            // Sand Dune Foreground Layer
            ctx.fillStyle = '#1c1108';
            ctx.beginPath();
            ctx.moveTo(0, height);
            ctx.lineTo(0, height * 0.82);
            ctx.quadraticCurveTo(width * 0.4, height * 0.78, width, height * 0.86);
            ctx.lineTo(width, height);
            ctx.closePath();
            ctx.fill();

            // Golden Dust Particles
            ctx.fillStyle = '#fbbf24';
            for (let p of particles) {
                p.x += p.vx;
                p.y += p.vy;
                if (p.x > width) p.x = 0;
                if (p.y > height) p.y = 0;
                if (p.y < 0) p.y = height;
                ctx.globalAlpha = p.alpha;
                ctx.beginPath();
                ctx.arc(p.x, p.y, p.size, 0, Math.PI * 2);
                ctx.fill();
            }
            ctx.globalAlpha = 1.0;

            requestAnimationFrame(render);
        };
        render();
    }

    // Canvas 2: Circular Minimap Radar
    initMinimapCanvas() {
        const canvas = document.getElementById('minimap-canvas');
        if (!canvas) return;
        const ctx = canvas.getContext('2d');
        const size = canvas.width = 140;
        canvas.height = 140;
        const center = size / 2;

        const renderRadar = () => {
            ctx.clearRect(0, 0, size, size);

            // Radar background
            ctx.fillStyle = '#141417';
            ctx.beginPath();
            ctx.arc(center, center, center - 2, 0, Math.PI * 2);
            ctx.fill();

            // Grid rings
            ctx.strokeStyle = 'rgba(245, 158, 11, 0.2)';
            ctx.lineWidth = 1;
            ctx.beginPath();
            ctx.arc(center, center, center * 0.5, 0, Math.PI * 2);
            ctx.stroke();

            // Simulated Roads
            ctx.strokeStyle = '#374151';
            ctx.lineWidth = 4;
            ctx.beginPath();
            ctx.moveTo(center - 50, center + 30);
            ctx.lineTo(center + 50, center - 30);
            ctx.moveTo(center - 20, center - 50);
            ctx.lineTo(center + 20, center + 50);
            ctx.stroke();

            // Blip 1: Mission Objective (Gold)
            ctx.fillStyle = '#f59e0b';
            ctx.beginPath();
            ctx.arc(center + 24, center - 22, 5, 0, Math.PI * 2);
            ctx.fill();

            // Blip 2: Police Unit (Flashing Red/Blue if wanted)
            if (this.playerState.wantedLevel > 0) {
                ctx.fillStyle = (Date.now() % 400 < 200) ? '#ef4444' : '#3b82f6';
                ctx.beginPath();
                ctx.arc(center - 32, center + 25, 6, 0, Math.PI * 2);
                ctx.fill();
            }

            // Blip 3: Garage / Mod shop (Cyan)
            ctx.fillStyle = '#06b6d4';
            ctx.beginPath();
            ctx.arc(center + 15, center + 35, 4, 0, Math.PI * 2);
            ctx.fill();

            // Center Player Marker (White Arrow)
            ctx.save();
            ctx.translate(center, center);
            ctx.rotate((this.playerState.playerHeading * Math.PI) / 180);
            ctx.fillStyle = '#ffffff';
            ctx.beginPath();
            ctx.moveTo(0, -9);
            ctx.lineTo(6, 7);
            ctx.lineTo(0, 4);
            ctx.lineTo(-6, 7);
            ctx.closePath();
            ctx.fill();
            ctx.restore();

            requestAnimationFrame(renderRadar);
        };
        renderRadar();
    }

    // Canvas 3: Interactive World Map of Rajasthan
    initWorldmapCanvas() {
        const canvas = document.getElementById('worldmap-canvas');
        if (!canvas) return;
        const ctx = canvas.getContext('2d');
        let width = canvas.width = canvas.parentElement.clientWidth || 800;
        let height = canvas.height = canvas.parentElement.clientHeight || 500;

        window.addEventListener('resize', () => {
            if (canvas.parentElement) {
                width = canvas.width = canvas.parentElement.clientWidth;
                height = canvas.height = canvas.parentElement.clientHeight;
            }
        });

        let hoverCity = null;

        canvas.addEventListener('mousemove', (e) => {
            const rect = canvas.getBoundingClientRect();
            const mouseX = e.clientX - rect.left;
            const mouseY = e.clientY - rect.top;
            hoverCity = null;
            for (let c of this.cities) {
                const dx = mouseX - c.x;
                const dy = mouseY - c.y;
                if (Math.sqrt(dx * dx + dy * dy) < 20) {
                    hoverCity = c;
                    break;
                }
            }
        });

        canvas.addEventListener('click', (e) => {
            if (hoverCity) {
                this.activeWaypoint = { x: hoverCity.x, y: hoverCity.y, label: hoverCity.name };
                this.showNotification('GPS WAYPOINT SET', `Destination set to ${hoverCity.name}.`);
                if (window.rajAudio) window.rajAudio.playSuccess();
            }
        });

        const renderMap = () => {
            ctx.clearRect(0, 0, width, height);

            // Desert Terrain Background
            ctx.fillStyle = '#1c1917';
            ctx.fillRect(0, 0, width, height);

            // Connect Highways
            ctx.strokeStyle = 'rgba(245, 158, 11, 0.4)';
            ctx.lineWidth = 3;
            ctx.beginPath();
            for (let i = 0; i < this.cities.length - 1; i++) {
                ctx.moveTo(this.cities[i].x, this.cities[i].y);
                ctx.lineTo(this.cities[i + 1].x, this.cities[i + 1].y);
            }
            ctx.stroke();

            // Draw Cities / Outposts
            for (let c of this.cities) {
                const isHover = (hoverCity && hoverCity.id === c.id);
                const isWaypoint = (this.activeWaypoint && this.activeWaypoint.label.includes(c.id));

                ctx.fillStyle = isWaypoint ? '#ef4444' : (isHover ? '#fbbf24' : '#d97706');
                ctx.beginPath();
                ctx.arc(c.x, c.y, isHover ? 10 : 7, 0, Math.PI * 2);
                ctx.fill();

                ctx.strokeStyle = '#fff';
                ctx.lineWidth = 1.5;
                ctx.stroke();

                ctx.fillStyle = '#f3f4f6';
                ctx.font = 'bold 12px sans-serif';
                ctx.fillText(c.name, c.x + 12, c.y + 4);
            }

            // Draw Active GPS Waypoint Pulse
            if (this.activeWaypoint) {
                const pulse = 12 + Math.sin(Date.now() * 0.008) * 4;
                ctx.strokeStyle = '#ef4444';
                ctx.lineWidth = 2;
                ctx.beginPath();
                ctx.arc(this.activeWaypoint.x, this.activeWaypoint.y, pulse, 0, Math.PI * 2);
                ctx.stroke();
            }

            requestAnimationFrame(renderMap);
        };
        renderMap();
    }

    // Canvas 4: Garage 3D Vehicle Inspection Renderer
    initGarageCanvas() {
        const canvas = document.getElementById('garage-canvas');
        if (!canvas) return;
        const ctx = canvas.getContext('2d');
        let width = canvas.width = canvas.parentElement.clientWidth || 500;
        let height = canvas.height = canvas.parentElement.clientHeight || 350;

        window.addEventListener('resize', () => {
            if (canvas.parentElement) {
                width = canvas.width = canvas.parentElement.clientWidth;
                height = canvas.height = canvas.parentElement.clientHeight;
            }
        });

        let rot = 0;
        const renderGarage = () => {
            ctx.clearRect(0, 0, width, height);
            const veh = this.vehicles[this.selectedVehIndex];
            const cx = width / 2;
            const cy = height / 2 + 30;

            // Turntable circular platform
            ctx.fillStyle = '#1c1917';
            ctx.beginPath();
            ctx.ellipse(cx, cy + 40, 140, 45, 0, 0, Math.PI * 2);
            ctx.fill();
            ctx.strokeStyle = 'rgba(245, 158, 11, 0.5)';
            ctx.lineWidth = 3;
            ctx.stroke();

            // Rotating 3D Vehicle Isometric Representation
            rot += 0.015;
            ctx.save();
            ctx.translate(cx, cy);

            const cos = Math.cos(rot);
            const sin = Math.sin(rot);

            // Vehicle Body Block
            ctx.fillStyle = veh.color;
            ctx.beginPath();
            ctx.moveTo(-70 * cos - 30 * sin, -25 - 20 * sin);
            ctx.lineTo(70 * cos - 30 * sin, -25 + 20 * sin);
            ctx.lineTo(70 * cos + 30 * sin, 15 + 20 * sin);
            ctx.lineTo(-70 * cos + 30 * sin, 15 - 20 * sin);
            ctx.closePath();
            ctx.fill();
            ctx.strokeStyle = '#ffffff';
            ctx.lineWidth = 2;
            ctx.stroke();

            // Cabin Roof
            ctx.fillStyle = '#09090b';
            ctx.beginPath();
            ctx.moveTo(-40 * cos - 20 * sin, -50 - 15 * sin);
            ctx.lineTo(35 * cos - 20 * sin, -50 + 15 * sin);
            ctx.lineTo(35 * cos + 20 * sin, -25 + 15 * sin);
            ctx.lineTo(-40 * cos + 20 * sin, -25 - 15 * sin);
            ctx.closePath();
            ctx.fill();

            // Wheels
            ctx.fillStyle = '#111827';
            [-50, 45].forEach(wx => {
                ctx.beginPath();
                ctx.arc(wx * cos, 25, 14, 0, Math.PI * 2);
                ctx.fill();
                ctx.strokeStyle = '#9ca3af';
                ctx.stroke();
            });

            ctx.restore();

            requestAnimationFrame(renderGarage);
        };
        renderGarage();
    }

    selectGarageVehicle(idx) {
        this.selectedVehIndex = idx;
        const veh = this.vehicles[idx];
        const nameEl = document.getElementById('garage-veh-name');
        const catEl = document.getElementById('garage-veh-cat');
        const speedEl = document.getElementById('garage-stat-speed');
        const accelEl = document.getElementById('garage-stat-accel');
        const handlingEl = document.getElementById('garage-stat-handling');

        if (nameEl) nameEl.textContent = veh.name;
        if (catEl) catEl.textContent = veh.cat;
        if (speedEl) speedEl.style.width = (veh.speed / 300) * 100 + '%';
        if (accelEl) accelEl.style.width = (10 - veh.accel) * 10 + '%';
        if (handlingEl) handlingEl.style.width = (veh.handling / 10) * 100 + '%';

        if (window.rajAudio) window.rajAudio.playTab();
    }

    bindEvents() {
        // Touch Joystick emulation
        const stick = document.getElementById('touch-stick-knob');
        const zone = document.getElementById('touch-joystick-zone');
        if (stick && zone) {
            let dragging = false;
            const onMove = (e) => {
                if (!dragging) return;
                const touch = e.touches ? e.touches[0] : e;
                const rect = zone.getBoundingClientRect();
                const cx = rect.left + rect.width / 2;
                const cy = rect.top + rect.height / 2;
                let dx = touch.clientX - cx;
                let dy = touch.clientY - cy;
                const dist = Math.min(Math.sqrt(dx * dx + dy * dy), 40);
                const angle = Math.atan2(dy, dx);
                stick.style.transform = `translate(${Math.cos(angle) * dist}px, ${Math.sin(angle) * dist}px)`;
                this.playerState.playerHeading = (angle * 180) / Math.PI + 90;
            };
            const onEnd = () => {
                dragging = false;
                stick.style.transform = `translate(0px, 0px)`;
            };
            zone.addEventListener('mousedown', () => dragging = true);
            zone.addEventListener('touchstart', () => dragging = true);
            window.addEventListener('mousemove', onMove);
            window.addEventListener('touchmove', onMove);
            window.addEventListener('mouseup', onEnd);
            window.addEventListener('touchend', onEnd);
        }
    }
}

window.rajUI = new RajasthanGameUI();
document.addEventListener('DOMContentLoaded', () => {
    window.rajUI.init();
});
