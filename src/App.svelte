<script>
  import Saturn from './components/Saturn.svelte';
  import Sidebar from './components/Sidebar.svelte';
  import { goals } from './stores/goals.js';
  
  let showAddModal = false;
  let selectedRing = 'inner';
  
  function handleAddGoal(event) {
    const { title, ring, orbitPosition } = event.detail;
    goals.add({
      title,
      ring,
      orbitPosition,
      subtasks: []
    });
    showAddModal = false;
  }
  
  function openAddModal(ring) {
    selectedRing = ring;
    showAddModal = true;
  }
</script>

<main class="app">
  <div class="saturn-container">
    <Saturn on:addGoal={(e) => openAddModal(e.detail.ring)} />
  </div>
  
  <Sidebar />
  
  {#if showAddModal}
    <div class="modal-overlay" on:click={() => showAddModal = false}>
      <div class="modal" on:click|stopPropagation>
        <h2>Add New Goal</h2>
        <p class="ring-info">Adding to: {selectedRing} ring</p>
        <form on:submit|preventDefault={(e) => {
          const form = e.target;
          handleAddGoal({
            detail: {
              title: form.title.value,
              ring: selectedRing,
              orbitPosition: Math.random()
            }
          });
        }}>
          <input type="text" name="title" placeholder="Goal title..." required autofocus />
          <div class="modal-buttons">
            <button type="button" class="cancel" on:click={() => showAddModal = false}>Cancel</button>
            <button type="submit" class="submit">Add Goal</button>
          </div>
        </form>
      </div>
    </div>
  {/if}
</main>

<style>
  .app {
    display: flex;
    width: 100%;
    height: 100vh;
    background: #050508;
    color: #e0e0e0;
  }
  
  .saturn-container {
    flex: 1;
    display: flex;
    align-items: center;
    justify-content: center;
    position: relative;
  }
  
  .modal-overlay {
    position: fixed;
    top: 0;
    left: 0;
    right: 0;
    bottom: 0;
    background: rgba(0, 0, 0, 0.8);
    display: flex;
    align-items: center;
    justify-content: center;
    z-index: 1000;
  }
  
  .modal {
    background: #1a1a1f;
    border: 1px solid #333;
    border-radius: 12px;
    padding: 24px;
    width: 320px;
  }
  
  .modal h2 {
    margin-bottom: 8px;
    color: #d4af37;
  }
  
  .ring-info {
    font-size: 12px;
    color: #888;
    margin-bottom: 16px;
    text-transform: capitalize;
  }
  
  .modal input {
    width: 100%;
    padding: 12px;
    background: #0a0a0c;
    border: 1px solid #333;
    border-radius: 6px;
    color: #e0e0e0;
    font-size: 14px;
  }
  
  .modal input:focus {
    outline: none;
    border-color: #d4af37;
  }
  
  .modal-buttons {
    display: flex;
    gap: 8px;
    margin-top: 16px;
  }
  
  .modal button {
    flex: 1;
    padding: 10px;
    border: none;
    border-radius: 6px;
    cursor: pointer;
    font-size: 14px;
  }
  
  .cancel {
    background: #333;
    color: #aaa;
  }
  
  .submit {
    background: #d4af37;
    color: #0a0a0c;
    font-weight: 600;
  }
</style>
