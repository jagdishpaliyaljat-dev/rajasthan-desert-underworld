// Rajasthan: The Desert Underworld - Advanced Vehicle & Driving Physics Engine (Phase 5)
// Supports all 19 Indian vehicles with authentic physics, terrain friction, fuel & damage

class RajasthanVehicleSimulator {
    constructor() {
        this.active = false;
        this.canvas = null;
        this.ctx = null;
        this.width = 0;
        this.height = 0;

        // Vehicle Roster (19 Archetypes)
        this.roster = [
            // Cars (7)
            { id: 'Thar4x4', name: 'Mahindra Thar 4x4 Desert Edition', cat: 'SUV', maxSpeed: 165, accel: 8.2, mass: 1750, torque: 300, fuelCap: 57, color: '#d97706', width: 44, length: 72, twoWheeler: false },
            { id: 'ScorpioN', name: 'Mahindra Scorpio N', cat: 'SUV', maxSpeed: 180, accel: 7.8, mass: 2100, torque: 370, fuelCap: 60, color: '#18181b', width: 46, length: 78, twoWheeler: false },
            { id: 'Fortuner', name: 'Toyota Fortuner VIP', cat: 'SUV', maxSpeed: 190, accel: 7.2, mass: 2250, torque: 500, fuelCap: 80, color: '#f8fafc', width: 48, length: 82, twoWheeler: false },
            { id: 'Bolero', name: 'Mahindra Bolero Camper', cat: 'SUV', maxSpeed: 130, accel: 12.0, mass: 1650, torque: 215, fuelCap: 60, color: '#78716c', width: 42, length: 74, twoWheeler: false },
            { id: 'Swift', name: 'Maruti Swift Sport', cat: 'Sedan', maxSpeed: 170, accel: 8.4, mass: 920, torque: 113, fuelCap: 37, color: '#ef4444', width: 38, length: 64, twoWheeler: false },
            { id: 'Creta', name: 'Hyundai Creta SX', cat: 'Sedan', maxSpeed: 185, accel: 8.0, mass: 1380, torque: 250, fuelCap: 50, color: '#3b82f6', width: 42, length: 70, twoWheeler: false },
            { id: 'Nexon', name: 'Tata Nexon Turbo', cat: 'Sedan', maxSpeed: 175, accel: 8.1, mass: 1420, torque: 260, fuelCap: 44, color: '#06b6d4', width: 42, length: 68, twoWheeler: false },

            // Motorcycles (5)
            { id: 'Bullet350', name: 'Royal Enfield Bullet 350', cat: 'Motorcycle', maxSpeed: 130, accel: 9.8, mass: 195, torque: 28, fuelCap: 13.5, color: '#000000', width: 18, length: 42, twoWheeler: true },
            { id: 'Classic350', name: 'Royal Enfield Classic 350', cat: 'Motorcycle', maxSpeed: 135, accel: 9.4, mass: 195, torque: 27, fuelCap: 13.0, color: '#713f12', width: 18, length: 42, twoWheeler: true },
            { id: 'Duke390', name: 'KTM Duke 390', cat: 'Motorcycle', maxSpeed: 170, accel: 5.2, mass: 168, torque: 37, fuelCap: 13.4, color: '#ea580c', width: 18, length: 40, twoWheeler: true },
            { id: 'Pulsar220', name: 'Bajaj Pulsar 220F', cat: 'Motorcycle', maxSpeed: 145, accel: 7.8, mass: 160, torque: 18.5, fuelCap: 15.0, color: '#1e3a8a', width: 18, length: 42, twoWheeler: true },
            { id: 'Splendor', name: 'Hero Splendor Plus', cat: 'Motorcycle', maxSpeed: 95, accel: 14.5, mass: 112, torque: 8.0, fuelCap: 9.8, color: '#475569', width: 16, length: 38, twoWheeler: true },

            // Commercial & Emergency (7)
            { id: 'AutoRickshaw', name: 'Bajaj Compact Auto-Rickshaw', cat: 'Commercial', maxSpeed: 65, accel: 16.0, mass: 350, torque: 19, fuelCap: 8.0, color: '#eab308', width: 34, length: 50, twoWheeler: false },
            { id: 'Tractor', name: 'Mahindra 575 DI Farm Tractor', cat: 'Commercial', maxSpeed: 40, accel: 18.0, mass: 2100, torque: 178, fuelCap: 48, color: '#dc2626', width: 46, length: 66, twoWheeler: false },
            { id: 'CityBus', name: 'Tata Marcopolo City Bus', cat: 'Commercial', maxSpeed: 90, accel: 22.0, mass: 8500, torque: 650, fuelCap: 160, color: '#16a34a', width: 56, length: 140, twoWheeler: false },
            { id: 'HighwayTruck', name: 'Tata Prima 10-Wheeler Truck', cat: 'Commercial', maxSpeed: 110, accel: 20.0, mass: 12000, torque: 1100, fuelCap: 350, color: '#b45309', width: 58, length: 150, twoWheeler: false },
            { id: 'CamperPickup', name: 'Mahindra Bolero Maxi Truck', cat: 'Commercial', maxSpeed: 120, accel: 13.5, mass: 1850, torque: 195, fuelCap: 55, color: '#f59e0b', width: 44, length: 76, twoWheeler: false },
            { id: 'PoliceSUV', name: 'Rajasthan Police Interceptor', cat: 'Emergency', maxSpeed: 185, accel: 7.5, mass: 2150, torque: 380, fuelCap: 65, color: '#1e40af', width: 46, length: 78, twoWheeler: false },
            { id: 'Ambulance', name: 'Force Traveller Ambulance', cat: 'Emergency', maxSpeed: 135, accel: 14.0, mass: 3100, torque: 240, fuelCap: 70, color: '#ffffff', width: 48, length: 86, twoWheeler: false }
        ];

        this.selectedRosterIndex = 0;
        this.currentVehicle = this.roster[0];

        // Physics State
        this.pos = { x: 400, y: 300 };
        this.velocity = 0; // km/h
        this.heading = 0; // degrees
        this.steerAngle = 0;
        this.isDrifting = false;
        this.currentGear = '1';
        this.currentRPM = 800;

        // Condition State
        this.health = 1000;
        this.maxHealth = 1000;
        this.fuel = 57;
        this.fuelCapacity = 57;

        // Petrol Pump Station Location
        this.petrolPump = { x: 750, y: 220, radius: 90 };

        // Terrain Features
        this.duneZone = { x: 100, y: 80, width: 350, height: 420 }; // Desert sand dunes

        // Controls input state
        this.input = {
            steer: 0,
            throttle: 0,
            handbrake: false
        };

        // Tire skid marks trail
        this.skidMarks = [];
    }

    init(canvasId) {
        this.canvas = document.getElementById(canvasId);
        if (!this.canvas) return;
        this.ctx = this.canvas.getContext('2d');
        this.resize();
        window.addEventListener('resize', () => this.resize());
        this.active = true;
        this.loop();
    }

    resize() {
        if (!this.canvas) return;
        this.width = this.canvas.width = this.canvas.parentElement ? this.canvas.parentElement.clientWidth : window.innerWidth;
        this.height = this.canvas.height = this.canvas.parentElement ? this.canvas.parentElement.clientHeight : window.innerHeight;
    }

    selectVehicle(index) {
        if (index < 0 || index >= this.roster.length) return;
        this.selectedRosterIndex = index;
        this.currentVehicle = this.roster[index];
        this.velocity = 0;
        this.health = 1000;
        this.maxHealth = 1000;
        this.fuel = this.currentVehicle.fuelCap;
        this.fuelCapacity = this.currentVehicle.fuelCap;

        if (window.rajUI) {
            window.rajUI.showNotification('VEHICLE SELECTED', `${this.currentVehicle.name} ready for driving.`);
        }
        if (window.rajAudio) window.rajAudio.playSuccess();
    }

    setSteer(value) {
        this.input.steer = Math.max(-1, Math.min(1, value));
    }

    setThrottle(value) {
        this.input.throttle = Math.max(-1, Math.min(1, value));
    }

    setHandbrake(engaged) {
        this.input.handbrake = engaged;
    }

    refuelVehicle() {
        if (this.fuel >= this.fuelCapacity) {
            if (window.rajUI) window.rajUI.showNotification('TANK FULL', 'Vehicle tank is already full.');
            return;
        }

        const needed = this.fuelCapacity - this.fuel;
        const cost = Math.round(needed * 105);

        if (window.rajUI && window.rajUI.playerState.cash >= cost) {
            window.rajUI.playerState.cash -= cost;
            this.fuel = this.fuelCapacity;
            window.rajUI.updateHUDDisplay();
            window.rajUI.showNotification('REFUELED AT PUMP', `Added ${Math.round(needed)}L for ₹${cost.toLocaleString('en-IN')}.`);
            if (window.rajAudio) window.rajAudio.playSuccess();
        } else {
            if (window.rajUI) window.rajUI.showNotification('REFUEL FAILED', 'Insufficient funds for petrol pump.');
            if (window.rajAudio) window.rajAudio.playAlert();
        }
    }

    repairVehicle() {
        this.health = this.maxHealth;
        if (window.rajUI) {
            window.rajUI.showNotification('VEHICLE REPAIRED', 'Bodywork restored and engine serviced.');
        }
        if (window.rajAudio) window.rajAudio.playSuccess();
    }

    updatePhysics(dt) {
        // Check if on sand dune or highway
        const onDunes = (
            this.pos.x >= this.duneZone.x && 
            this.pos.x <= this.duneZone.x + this.duneZone.width &&
            this.pos.y >= this.duneZone.y && 
            this.pos.y <= this.duneZone.y + this.duneZone.height
        );

        const surfaceGrip = onDunes ? 0.55 : 1.0;
        const drag = onDunes ? 0.96 : 0.985;

        // Fuel depletion
        if (Math.abs(this.velocity) > 1 || Math.abs(this.input.throttle) > 0.05) {
            const burn = (Math.abs(this.velocity) * 0.00015 + 0.00005) * dt;
            this.fuel = Math.max(0, this.fuel - burn);
        }

        if (this.fuel <= 0) {
            this.input.throttle = 0; // Engine stalls
        }

        // Throttle & acceleration
        const maxV = this.currentVehicle.maxSpeed;
        const accelRate = (maxV / this.currentVehicle.accel) * 0.45;

        if (this.input.throttle > 0 && this.fuel > 0 && this.health > 0) {
            this.velocity = Math.min(maxV, this.velocity + accelRate * this.input.throttle * dt * surfaceGrip);
        } else if (this.input.throttle < 0 && this.fuel > 0 && this.health > 0) {
            if (this.velocity > 2) {
                this.velocity = Math.max(0, this.velocity - 90 * dt); // Foot brake
            } else {
                this.velocity = Math.max(-35, this.velocity - 25 * dt); // Reverse
            }
        } else {
            this.velocity *= drag; // Natural rolling resistance
        }

        // Handbrake
        if (this.input.handbrake) {
            this.velocity *= 0.94;
            this.isDrifting = Math.abs(this.velocity) > 25;
        } else {
            this.isDrifting = Math.abs(this.input.steer) > 0.6 && Math.abs(this.velocity) > 60 && onDunes;
        }

        // Steering rotation
        const turnSpeed = (this.currentVehicle.twoWheeler ? 110 : 85) * (this.isDrifting ? 1.5 : 1.0);
        if (Math.abs(this.velocity) > 2) {
            const dir = this.velocity >= 0 ? 1 : -1;
            this.heading += this.input.steer * (turnSpeed * (this.velocity / maxV)) * dt * dir;
        }

        // Move position
        const rad = (this.heading * Math.PI) / 180;
        const vx = Math.cos(rad) * (this.velocity * 0.35);
        const vy = Math.sin(rad) * (this.velocity * 0.35);
        this.pos.x += vx * dt;
        this.pos.y += vy * dt;

        // Keep inside screen / wrap with border collision
        if (this.pos.x < 30 || this.pos.x > this.width - 30 || this.pos.y < 30 || this.pos.y > this.height - 30) {
            this.health = Math.max(0, this.health - Math.abs(this.velocity) * 2.5);
            this.velocity = -this.velocity * 0.4; // Bounce
            if (window.rajAudio) window.rajAudio.playAlert();
        }

        this.pos.x = Math.max(35, Math.min(this.width - 35, this.pos.x));
        this.pos.y = Math.max(35, Math.min(this.height - 35, this.pos.y));

        // Add skidmarks
        if (this.isDrifting && Math.abs(this.velocity) > 20) {
            this.skidMarks.push({ x: this.pos.x, y: this.pos.y, alpha: 0.6 });
            if (this.skidMarks.length > 150) this.skidMarks.shift();
        }

        // Transmission Gear & RPM
        if (this.velocity < 0) {
            this.currentGear = 'R';
            this.currentRPM = 1200 + Math.abs(this.velocity) * 60;
        } else if (this.velocity < 30) {
            this.currentGear = '1';
            this.currentRPM = 800 + this.velocity * 80;
        } else if (this.velocity < 65) {
            this.currentGear = '2';
            this.currentRPM = 1100 + (this.velocity - 30) * 75;
        } else if (this.velocity < 105) {
            this.currentGear = '3';
            this.currentRPM = 1400 + (this.velocity - 65) * 65;
        } else if (this.velocity < 145) {
            this.currentGear = '4';
            this.currentRPM = 1800 + (this.velocity - 105) * 55;
        } else {
            this.currentGear = '5';
            this.currentRPM = 2200 + (this.velocity - 145) * 45;
        }
    }

    render() {
        if (!this.ctx) return;
        const ctx = this.ctx;
        ctx.clearRect(0, 0, this.width, this.height);

        // 1. Asphalt Road Network
        ctx.fillStyle = '#1c1917';
        ctx.fillRect(0, 0, this.width, this.height);

        // Thar Desert Dunes Zone
        ctx.fillStyle = '#b45309';
        ctx.fillRect(this.duneZone.x, this.duneZone.y, this.duneZone.width, this.duneZone.height);
        ctx.strokeStyle = '#d97706';
        ctx.lineWidth = 2;
        ctx.strokeRect(this.duneZone.x, this.duneZone.y, this.duneZone.width, this.duneZone.height);
        ctx.fillStyle = '#fef3c7';
        ctx.font = 'bold 12px sans-serif';
        ctx.fillText('THAR SAND DUNES (OFF-ROAD DRIFT ZONE)', this.duneZone.x + 15, this.duneZone.y + 25);

        // Highway Strip
        ctx.fillStyle = '#27272a';
        ctx.fillRect(0, this.height * 0.65, this.width, 100);
        ctx.strokeStyle = '#eab308';
        ctx.lineWidth = 3;
        ctx.setLineDash([20, 15]);
        ctx.beginPath();
        ctx.moveTo(0, this.height * 0.65 + 50);
        ctx.lineTo(this.width, this.height * 0.65 + 50);
        ctx.stroke();
        ctx.setLineDash([]);

        // 2. Petrol Pump Station
        ctx.fillStyle = '#065f46';
        ctx.beginPath();
        ctx.arc(this.petrolPump.x, this.petrolPump.y, 45, 0, Math.PI * 2);
        ctx.fill();
        ctx.strokeStyle = '#10b981';
        ctx.lineWidth = 3;
        ctx.stroke();
        ctx.fillStyle = '#ffffff';
        ctx.font = 'bold 11px sans-serif';
        ctx.fillText('⛽ PETROL PUMP', this.petrolPump.x - 42, this.petrolPump.y - 5);
        ctx.fillText('₹105/L', this.petrolPump.x - 18, this.petrolPump.y + 12);

        // 3. Skid Marks
        ctx.fillStyle = '#0a0a0c';
        for (let i = 0; i < this.skidMarks.length; i++) {
            const sm = this.skidMarks[i];
            ctx.globalAlpha = sm.alpha;
            ctx.beginPath();
            ctx.arc(sm.x, sm.y, 4, 0, Math.PI * 2);
            ctx.fill();
            sm.alpha -= 0.001;
        }
        ctx.globalAlpha = 1.0;

        // 4. Vehicle Body
        ctx.save();
        ctx.translate(this.pos.x, this.pos.y);
        ctx.rotate((this.heading * Math.PI) / 180);

        const w = this.currentVehicle.width;
        const l = this.currentVehicle.length;

        // Shadow
        ctx.fillStyle = 'rgba(0, 0, 0, 0.4)';
        ctx.fillRect(-l / 2 + 4, -w / 2 + 4, l, w);

        // Main Chassis
        ctx.fillStyle = this.currentVehicle.color;
        ctx.beginPath();
        ctx.roundRect(-l / 2, -w / 2, l, w, this.currentVehicle.twoWheeler ? 8 : 6);
        ctx.fill();
        ctx.strokeStyle = '#ffffff';
        ctx.lineWidth = 1.5;
        ctx.stroke();

        // Windshield & Roof
        if (!this.currentVehicle.twoWheeler) {
            ctx.fillStyle = '#09090b';
            ctx.fillRect(-l * 0.2, -w * 0.38, l * 0.45, w * 0.76);
            // Headlights
            ctx.fillStyle = '#fef08a';
            ctx.fillRect(l / 2 - 3, -w * 0.4, 4, 8);
            ctx.fillRect(l / 2 - 3, w * 0.4 - 8, 4, 8);
            // Taillights
            ctx.fillStyle = '#ef4444';
            ctx.fillRect(-l / 2 - 1, -w * 0.4, 3, 8);
            ctx.fillRect(-l / 2 - 1, w * 0.4 - 8, 3, 8);
        } else {
            // Motorcycle handlebar & rider
            ctx.fillStyle = '#e2e8f0';
            ctx.fillRect(-6, -w * 0.6, 12, w * 1.2);
            ctx.fillStyle = '#1e293b';
            ctx.beginPath();
            ctx.arc(0, 0, 8, 0, Math.PI * 2);
            ctx.fill();
        }

        // Damage Smoke / Fire Effects
        if (this.health < 300 && this.health > 0) {
            ctx.fillStyle = 'rgba(100, 100, 100, 0.7)';
            ctx.beginPath();
            ctx.arc(l / 2 - 10 + Math.random() * 8, Math.random() * 8 - 4, 8 + Math.random() * 6, 0, Math.PI * 2);
            ctx.fill();
        }
        if (this.health < 100 && this.health > 0) {
            ctx.fillStyle = '#ef4444';
            ctx.beginPath();
            ctx.arc(l / 2 - 8, Math.random() * 6 - 3, 6, 0, Math.PI * 2);
            ctx.fill();
        }

        ctx.restore();

        // 5. Check Petrol Pump Proximity
        const dx = this.pos.x - this.petrolPump.x;
        const dy = this.pos.y - this.petrolPump.y;
        const distToPump = Math.sqrt(dx * dx + dy * dy);
        const refuelPrompt = document.getElementById('refuel-prompt-btn');
        if (refuelPrompt) {
            refuelPrompt.style.display = (distToPump < this.petrolPump.radius) ? 'block' : 'none';
        }

        // 6. Update HUD Elements
        const speedNum = document.getElementById('veh-sim-speed');
        const gearNum = document.getElementById('veh-sim-gear');
        const rpmNum = document.getElementById('veh-sim-rpm');
        const fuelNum = document.getElementById('veh-sim-fuel');
        const healthNum = document.getElementById('veh-sim-health');

        if (speedNum) speedNum.textContent = Math.round(Math.abs(this.velocity));
        if (gearNum) gearNum.textContent = this.currentGear;
        if (rpmNum) rpmNum.textContent = Math.round(this.currentRPM);
        if (fuelNum) fuelNum.textContent = Math.round((this.fuel / this.fuelCapacity) * 100) + '%';
        if (healthNum) healthNum.textContent = Math.round((this.health / this.maxHealth) * 100) + '%';
    }

    loop() {
        if (!this.active) return;
        this.updatePhysics(1 / 60);
        this.render();
        requestAnimationFrame(() => this.loop());
    }
}

window.rajVehSim = new RajasthanVehicleSimulator();
