<script>
  import { onMount } from 'svelte';
  import { goals, activeGoals } from '../stores/goals.js';
  import StarField from './StarField.svelte';
  
  export let onAddGoal = () => {};
  
  let canvas;
  let ctx;
  let width, height;
  let centerX, centerY;
  let saturnRadius = 120;
  let ringSpacing = 80;
  
  // Ring definitions
  const rings = [
    { name: 'inner', label: 'This Week', radius: saturnRadius + ringSpacing * 0.5 },
    { name: 'middle', label: 'This Month', radius: saturnRadius + ringSpacing * 1.5 },
    { name: 'outer', label: 'Long Horizon', radius: saturnRadius + ringSpacing * 2.5 }
  ];
  // Color codes per ring for moons
  const ringColors = {
    inner: '#4af',
    middle: '#fa4',
    outer: '#a4f'
  };
  
  let hoveredMoon = null;
  let mousePos = { x: 0, y: 0 };
  
  onMount(() => {
    ctx = canvas.getContext('2d');
    resize();
    window.addEventListener('resize', resize);
    animate();
    
    return () => {
      window.removeEventListener('resize', resize);
    };
  });
  
  function resize() {
    const rect = canvas.parentElement.getBoundingClientRect();
    width = rect.width;
    height = rect.height;
    canvas.width = width;
    canvas.height = height;
    centerX = width / 2;
    centerY = height / 2;
  }
  
  function animate() {
    draw();
    requestAnimationFrame(animate);
  }
  
  function draw() {
    // Clear with deep space
    ctx.fillStyle = '#050508';
    ctx.fillRect(0, 0, width, height);
    
    // Draw star field
    drawStarField();
    
    // Draw rings
    rings.forEach((ring, i) => {
      drawRing(ring.radius, i === 0);
    });
    
    // Draw moons (with error handling)
    $activeGoals.forEach(moon => {
      try {
        drawMoon(moon);
      } catch (e) {
        console.error('Error drawing moon:', e);
      }
    });
    
    // Draw Saturn body
    drawSaturn();
    
    // Draw hexagram
    drawHexagram();
  }
  
  function drawStarField() {
    // Static stars in background - generate once
    const seed = 12345;
    for (let i = 0; i < 200; i++) {
      const x = (Math.sin(i * seed) * 0.5 + 0.5) * width;
      const y = (Math.cos(i * seed * 1.3) * 0.5 + 0.5) * height;
      const size = (Math.sin(i * 0.7) * 0.5 + 0.5) * 2 + 0.5;
      const brightness = (Math.cos(i * 0.5) * 0.3 + 0.5) * 0.6;
      
      ctx.beginPath();
      ctx.arc(x, y, size, 0, Math.PI * 2);
      ctx.fillStyle = `rgba(200, 220, 255, ${brightness})`;
      ctx.fill();
    }
  }
  
  function drawRing(radius, isInner) {
    ctx.beginPath();
    ctx.arc(centerX, centerY, radius, 0, Math.PI * 2);
    ctx.strokeStyle = isInner ? 'rgba(255, 255, 255, 0.15)' : 'rgba(255, 255, 255, 0.08)';
    ctx.lineWidth = 1;
    ctx.stroke();
    
    // Draw tick marks (clock positions)
    for (let i = 0; i < 12; i++) {
      const angle = (i / 12) * Math.PI * 2 - Math.PI / 2;
      const innerR = radius - 4;
      const outerR = radius + 4;
      
      ctx.beginPath();
      ctx.moveTo(
        centerX + Math.cos(angle) * innerR,
        centerY + Math.sin(angle) * innerR
      );
      ctx.lineTo(
        centerX + Math.cos(angle) * outerR,
        centerY + Math.sin(angle) * outerR
      );
      ctx.strokeStyle = 'rgba(255, 255, 255, 0.2)';
      ctx.stroke();
    }
  }
  
  function drawMoon(moon) {
    const ring = rings.find(r => r.name === moon.ring);
    if (!ring) return;
    
    // Calculate position on ring (orbitPosition 0-1 maps to angle)
    const angle = moon.orbitPosition * Math.PI * 2 - Math.PI / 2;
    const x = centerX + Math.cos(angle) * ring.radius;
    const y = centerY + Math.sin(angle) * ring.radius;
    
    // Moon color by ring
    const color = ringColors[moon.ring] || '#d4af37';
    // Moon size based on priority
    const baseSize = moon.size === 'large' ? 18 : moon.size === 'small' ? 10 : 14;
    const pulse = Math.sin(Date.now() / 1000) * 2;
    const size = baseSize + (moon.status === 'active' ? pulse : 0);
    
    // Draw glow
    const gradient = ctx.createRadialGradient(x, y, 0, x, y, size * 2);
    gradient.addColorStop(0, `${color}66`);
    gradient.addColorStop(1, 'rgba(212, 175, 55, 0)');
    ctx.beginPath();
    ctx.arc(x, y, size * 2, 0, Math.PI * 2);
    ctx.fillStyle = gradient;
    ctx.fill();
    
    // Draw moon body
    ctx.beginPath();
    ctx.arc(x, y, size, 0, Math.PI * 2);
    ctx.fillStyle = moon.status === 'stalled' ? '#666' : color;
    ctx.fill();
    
    // Draw border
    ctx.strokeStyle = '#fff';
    ctx.lineWidth = 2;
    ctx.stroke();
    
    // Draw subtasks as trailing particles
    if (moon.subtasks && moon.subtasks.length > 0) {
      moon.subtasks.forEach((subtask, i) => {
        const trailAngle = angle - (i + 1) * 0.15;
        const trailDist = 25 + i * 8;
        const tx = x + Math.cos(trailAngle) * trailDist;
        const ty = y + Math.sin(trailAngle) * trailDist;
        
        ctx.beginPath();
        ctx.arc(tx, ty, subtask.completed ? 4 : 3, 0, Math.PI * 2);
        ctx.fillStyle = subtask.completed ? '#4a9' : color + '99';
        ctx.fill();
      });
    }
  }
  
  function drawSaturn() {
    // Saturn body gradient
    const gradient = ctx.createRadialGradient(
      centerX - 30, centerY - 30, 0,
      centerX, centerY, saturnRadius
    );
    gradient.addColorStop(0, '#4a4a52');
    gradient.addColorStop(0.5, '#2a2a30');
    gradient.addColorStop(1, '#1a1a1f');
    
    // Draw body
    ctx.beginPath();
    ctx.arc(centerX, centerY, saturnRadius, 0, Math.PI * 2);
    ctx.fillStyle = gradient;
    ctx.fill();
    
    // Draw rings around Saturn (the actual Saturn rings)
    ctx.save();
    ctx.translate(centerX, centerY);
    ctx.scale(1, 1);
    
    // Inner ring
    ctx.beginPath();
    ctx.arc(0, 0, saturnRadius + 20, 0, Math.PI * 2);
    ctx.strokeStyle = 'rgba(180, 160, 140, 0.4)';
    ctx.lineWidth = 8;
    ctx.stroke();
    
    // Outer ring
    ctx.beginPath();
    ctx.arc(0, 0, saturnRadius + 35, 0, Math.PI * 2);
    ctx.strokeStyle = 'rgba(160, 140, 120, 0.3)';
    ctx.lineWidth = 12;
    ctx.stroke();
    
    ctx.restore();
    
    // Border
    ctx.beginPath();
    ctx.arc(centerX, centerY, saturnRadius, 0, Math.PI * 2);
    ctx.strokeStyle = '#3a3a42';
    ctx.lineWidth = 2;
    ctx.stroke();
  }
  
  function drawHexagram() {
    const size = 40;
    const points = 6;
    const innerR = 15;
    const outerR = size;
    
    ctx.save();
    ctx.translate(centerX, centerY);
    
    // Rotate slowly
    ctx.rotate(Date.now() / 10000);
    
    // Draw hexagram (two triangles)
    ctx.strokeStyle = '#d4af37';
    ctx.lineWidth = 2;
    
    // Triangle 1
    ctx.beginPath();
    for (let i = 0; i <= points; i++) {
      const angle = (i / points) * Math.PI * 2 - Math.PI / 2;
      const x = Math.cos(angle) * outerR;
      const y = Math.sin(angle) * outerR;
      if (i === 0) ctx.moveTo(x, y);
      else ctx.lineTo(x, y);
    }
    ctx.closePath();
    ctx.stroke();
    
    // Triangle 2 (inverted)
    ctx.beginPath();
    for (let i = 0; i <= points; i++) {
      const angle = (i / points) * Math.PI * 2 - Math.PI / 2 + Math.PI / points;
      const x = Math.cos(angle) * outerR;
      const y = Math.sin(angle) * outerR;
      if (i === 0) ctx.moveTo(x, y);
      else ctx.lineTo(x, y);
    }
    ctx.closePath();
    ctx.stroke();
    
    // Inner circle
    ctx.beginPath();
    ctx.arc(0, 0, innerR, 0, Math.PI * 2);
    ctx.strokeStyle = 'rgba(212, 175, 55, 0.5)';
    ctx.stroke();
    
    ctx.restore();
  }
  
  function handleClick(event) {
    const rect = canvas.getBoundingClientRect();
    const x = event.clientX - rect.left;
    const y = event.clientY - rect.top;
    
    // Check if click is on a ring (to add goal)
    const dist = Math.sqrt((x - centerX) ** 2 + (y - centerY) ** 2);
    
    // Find which ring was clicked
    for (let i = 0; i < rings.length; i++) {
      const ring = rings[i];
      if (Math.abs(dist - ring.radius) < 15) {
        // Calculate orbit position from click angle
        const angle = Math.atan2(y - centerY, x - centerX);
        const orbitPosition = ((angle + Math.PI / 2) / (Math.PI * 2) + 1) % 1;
        
        onAddGoal({ detail: { ring: ring.name } });
        return;
      }
    }
  }
</script>

<canvas 
  bind:this={canvas} 
  on:click={handleClick}
  class="saturn-canvas"
></canvas>

<style>
  .saturn-canvas {
    width: 100%;
    height: 100%;
    cursor: pointer;
  }
</style>
