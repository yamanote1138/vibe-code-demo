<template>
  <div class="min-h-screen bg-gray-200 flex flex-col items-center justify-center p-4">
    <!-- Yamanote-style top stripe -->
    <div class="fixed top-0 left-0 right-0 h-3 bg-[#80C241]"></div>

    <!-- Train-style card -->
    <div class="bg-white rounded-2xl max-w-lg w-full shadow-xl border-4 border-[#80C241] overflow-hidden">
      <!-- Green header bar -->
      <div class="bg-[#80C241] px-6 py-4 flex items-center gap-3">
        <div class="w-10 h-10 rounded-full bg-white flex items-center justify-center font-bold text-[#80C241] text-sm border-2 border-white">BB</div>
        <div>
          <h1 class="text-xl font-bold text-white tracking-wide">Rap Generator</h1>
          <p class="text-green-100 text-xs">Beastie Boys style, no cap</p>
        </div>
      </div>

      <!-- Station-style route indicator -->
      <div class="flex items-center justify-center gap-2 py-3 bg-gray-50 border-b border-gray-200">
        <div class="w-3 h-3 rounded-full bg-gray-300"></div>
        <div class="w-8 h-0.5 bg-gray-300"></div>
        <div class="w-4 h-4 rounded-full bg-[#80C241] ring-2 ring-[#80C241]/30"></div>
        <div class="w-8 h-0.5 bg-gray-300"></div>
        <div class="w-3 h-3 rounded-full bg-gray-300"></div>
        <div class="w-8 h-0.5 bg-gray-300"></div>
        <div class="w-3 h-3 rounded-full bg-gray-300"></div>
      </div>

      <div class="p-6 space-y-4">
        <div>
          <label class="text-gray-600 text-xs font-bold uppercase tracking-wider mb-1 block">Name</label>
          <input
            v-model="name"
            type="text"
            placeholder="e.g. Alex"
            class="w-full px-4 py-3 rounded-lg bg-gray-100 border-2 border-gray-200 text-gray-800 placeholder-gray-400 focus:outline-none focus:border-[#80C241] transition-colors"
          />
        </div>

        <div>
          <label class="text-gray-600 text-xs font-bold uppercase tracking-wider mb-1 block">Describe them (comma separated)</label>
          <input
            v-model="words"
            type="text"
            placeholder="e.g. funny, tall, loves pizza"
            class="w-full px-4 py-3 rounded-lg bg-gray-100 border-2 border-gray-200 text-gray-800 placeholder-gray-400 focus:outline-none focus:border-[#80C241] transition-colors"
          />
        </div>

        <button
          @click="generate"
          :disabled="!name || !words"
          class="w-full py-3 rounded-lg bg-[#80C241] text-white font-bold text-lg hover:bg-[#6aad2e] transition-all disabled:opacity-30 disabled:cursor-not-allowed active:scale-95"
        >
          Drop a Verse
        </button>
      </div>

      <!-- Result area -->
      <div v-if="rap" class="bg-gray-50 border-t-2 border-[#80C241] p-6">
        <p class="text-gray-400 text-xs uppercase tracking-wider mb-3 text-center">Now performing...</p>
        <pre class="text-lg font-bold text-gray-800 leading-relaxed whitespace-pre-wrap text-center font-sans">{{ rap }}</pre>

        <!-- Voice controls -->
        <div class="mt-5 space-y-3">
          <!-- Voice picker (singing voices only) -->
          <div v-if="singingVoices.length > 0">
            <label class="text-gray-400 text-xs uppercase tracking-wider block mb-1">Voice</label>
            <select
              v-model="selectedVoice"
              class="w-full px-3 py-2 rounded-lg bg-gray-100 border-2 border-gray-200 text-gray-800 text-sm focus:outline-none focus:border-[#80C241]"
            >
              <option v-for="(v, i) in singingVoices" :key="i" :value="i">{{ v.name }}</option>
            </select>
          </div>

          <!-- Pitch slider -->
          <div>
            <label class="text-gray-400 text-xs uppercase tracking-wider block mb-1">Pitch: {{ pitch.toFixed(1) }}</label>
            <input type="range" v-model.number="pitch" min="0" max="2" step="0.1" class="w-full accent-[#80C241]" />
            <div class="flex justify-between text-xs text-gray-400">
              <span>Demon</span>
              <span>Normal</span>
              <span>Chipmunk</span>
            </div>
          </div>

          <!-- Speed slider -->
          <div>
            <label class="text-gray-400 text-xs uppercase tracking-wider block mb-1">Speed: {{ rate.toFixed(1) }}</label>
            <input type="range" v-model.number="rate" min="0.1" max="3" step="0.1" class="w-full accent-[#80C241]" />
            <div class="flex justify-between text-xs text-gray-400">
              <span>Sloth</span>
              <span>Normal</span>
              <span>Auctioneer</span>
            </div>
          </div>

          <!-- Speak + Next buttons -->
          <div class="flex items-center justify-center gap-4 pt-2">
            <button
              @click="speak"
              class="px-5 py-2 rounded-full bg-[#80C241] text-white font-bold flex items-center gap-2 hover:bg-[#6aad2e] transition-all active:scale-90"
            >
              🎤 Spit it!
            </button>
            <button
              @click="generate"
              class="text-[#80C241] hover:text-[#6aad2e] text-sm font-medium underline transition-colors"
            >
              Another verse?
            </button>
          </div>
        </div>
      </div>
    </div>

    <!-- Bottom stripe -->
    <div class="fixed bottom-0 left-0 right-0 h-3 bg-[#80C241]"></div>
  </div>
</template>

<script setup>
const name = ref('')
const words = ref('')
const rap = ref('')
const pitch = ref(1.0)
const rate = ref(1.0)
const allVoices = ref([])
const selectedVoice = ref(0)

// macOS novelty/singing voices
const singingVoiceNames = [
  'Cellos', 'Good News', 'Bad News', 'Bells', 'Pipe Organ',
  'Trinoids', 'Whisper', 'Boing', 'Bubbles', 'Zarvox',
  'Albert', 'Bahh', 'Jester', 'Organ', 'Superstar',
]

const singingVoices = computed(() => {
  const matches = allVoices.value.filter(v =>
    singingVoiceNames.some(s => v.name.includes(s))
  )
  // Fall back to all voices if no singing voices found
  return matches.length > 0 ? matches : allVoices.value
})

function loadVoices() {
  allVoices.value = window.speechSynthesis.getVoices()
}

onMounted(() => {
  loadVoices()
  window.speechSynthesis.onvoiceschanged = loadVoices
})

function pick(arr) {
  return arr[Math.floor(Math.random() * arr.length)]
}

// Rhyme banks keyed by trait keywords
const rhymeBank = {
  funny: [
    ["cracking jokes all day no doubt", "making everybody laugh and shout"],
    ["got the humor, got the flow", "funniest person that you know"],
    ["punchlines flying left and right", "comedy game is outta sight"],
  ],
  tall: [
    ["standing tall above the crowd", "head up high and super proud"],
    ["reaching up to touch the sky", "other people wonder why"],
    ["tallest one in every room", "growing upward, zoom zoom zoom"],
  ],
  short: [
    ["compact but they pack a punch", "toughest one in any bunch"],
    ["small in size but big in heart", "blowing up the charts like art"],
    ["fun size like a candy bar", "gonna be a superstar"],
  ],
  smart: [
    ["brain so big it needs its own zip code", "knowledge dropping, heavy load"],
    ["acing tests without a sweat", "smartest one you ever met"],
    ["big brain moves all day all night", "every answer coming right"],
  ],
  fast: [
    ["moving quick like lightning speed", "leaving everybody in the lead"],
    ["zoom zoom zoom across the track", "blink your eyes they won't come back"],
    ["faster than a rocket ship", "never ever gonna slip"],
  ],
  strong: [
    ["muscles flexing, looking tough", "one rep? nah that's not enough"],
    ["strong enough to lift a truck", "full of power, full of pluck"],
    ["built like a superhero, no joke", "strongest person, not a hoax"],
  ],
  kind: [
    ["kindest heart you'll ever find", "always helpful, always kind"],
    ["spreading love in every way", "brighten up your darkest day"],
    ["nice to everyone they meet", "making life a little sweet"],
  ],
  cool: [
    ["cooler than a polar bear", "ice cold style and zero care"],
    ["smooth as ice and twice as nice", "don't need to think about it twice"],
    ["cool factor at a hundred ten", "coolest now and coolest then"],
  ],
  pizza: [
    ["pepperoni running through their veins", "pizza love that never wanes"],
    ["stuffed crust dreams and cheesy nights", "every slice a pure delight"],
    ["pizza party every day", "that's the only thing to say"],
  ],
  silly: [
    ["acting goofy, having fun", "silliest under the sun"],
    ["making faces, being weird", "silliness is never feared"],
    ["goofball champion of the year", "everybody stop and cheer"],
  ],
  gamer: [
    ["got the controller locked and loaded", "high score list? already noted"],
    ["respawning, never staying down", "greatest gamer in the town"],
    ["combo moves and victory screams", "living out their pixel dreams"],
  ],
  sporty: [
    ["MVP of every game", "hall of fame and hall of fame"],
    ["scoring goals and making plays", "dominating all the days"],
    ["athletic legend on the rise", "winning every single prize"],
  ],
  loud: [
    ["hear them coming from a mile away", "got a lot of things to say"],
    ["volume cranked up to eleven", "loudest voice this side of heaven"],
    ["BOOM goes the dynamite sound", "loudest person to be found"],
  ],
  quiet: [
    ["silent type but don't be fooled", "quiet confidence is the rule"],
    ["moving silent like a ghost", "that's the one you'll notice most"],
    ["quiet power, ninja stealth", "secret weapon, hidden wealth"],
  ],
  dance: [
    ["busting moves upon the floor", "everybody screaming more"],
    ["dancing like they just don't care", "funky feet up in the air"],
    ["groove machine from head to toe", "watch them steal the whole dang show"],
  ],
  hungry: [
    ["stomach growling all the time", "snack attack is not a crime"],
    ["eating everything in sight", "breakfast lunch and dinner right"],
    ["hungry like a grizzly bear", "find the snacks? they're already there"],
  ],
  minecraft: [
    ["mining diamonds all day long", "building kingdoms super strong"],
    ["creepers running when they see", "the greatest miner there could be"],
    ["block by block they build it up", "diamond pickaxe? yep, what's up"],
  ],
  roblox: [
    ["robux stacking to the sky", "obby master jumping high"],
    ["roblox legend on the scene", "greatest player ever seen"],
    ["server hopping all day long", "roblox game forever strong"],
  ],
  fortnite: [
    ["dropping in from the battle bus", "victory royale, no fuss"],
    ["building walls up to the sky", "other players wonder why"],
    ["storm is closing? not a worry", "winning games in such a hurry"],
  ],
  cat: [
    ["cat lover with the purr power", "kitten vibes at any hour"],
    ["whiskers twitching, meow meow", "feline fan and they know how"],
    ["cat person to the very core", "always wanting just one more"],
  ],
  dog: [
    ["dog lover with the puppy eyes", "fetching compliments, no lies"],
    ["best friend to every single pup", "tail is wagging, what is up"],
    ["dog person and they're super proud", "barking loud above the crowd"],
  ],
  sleepy: [
    ["napping is their superpower", "snoozing every single hour"],
    ["pillow fort commander supreme", "living life inside a dream"],
    ["yawning big and staying chill", "sleeping is their greatest skill"],
  ],
}

// Intros - Beastie Boys style hype lines
const intros = [
  "Well my name's {name} and I'm here to say",
  "Listen up y'all it's {name} okay",
  "Now {name}'s in the house and it's going DOWN",
  "Kick it! One two three, it's {name} you see",
  "Well here comes {name}, stepping up to the mic",
  "Yo! It's {name} and I'm feeling TIGHT",
  "Check check one two, {name}'s coming through",
  "Bust it! {name}'s here, let me make it clear",
]

// Outros
const outros = [
  "Yeah! That's {name}! ... WHAT!",
  "Mic drop! {name} out!",
  "{name}! {name}! {name}!",
  "And that's how {name} rolls! PEACE!",
  "Beastie style! {name} for LIFE!",
  "You can't stop {name}! Nobody can!",
  "Give it up for {name}! YEAHHH!",
]

// Generic rhymes for traits we don't have specific ones for
const genericRhymes = [
  ["they got the style, they got the flair", "nobody else can even compare"],
  ["living life and having fun", "greatest person under the sun"],
  ["stepping up and taking charge", "personality extra large"],
  ["one of a kind and that's a fact", "coolness is completely intact"],
  ["legend status, lock it in", "everywhere they go they win"],
]

function getRhymingCouplet(trait) {
  const key = trait.toLowerCase().trim()
  for (const [keyword, couplets] of Object.entries(rhymeBank)) {
    if (key.includes(keyword)) return pick(couplets)
  }
  return pick(genericRhymes)
}

function generate() {
  if (!name.value || !words.value) return

  const firstName = name.value.trim().split(' ')[0]
  const traits = words.value.split(',').filter(w => w.trim())

  // Pick 2 different traits for variety
  const trait1 = pick(traits)
  let trait2 = traits.length > 1 ? pick(traits.filter(t => t !== trait1)) : trait1
  if (!trait2) trait2 = trait1

  const [line1a, line1b] = getRhymingCouplet(trait1)
  const [line2a, line2b] = getRhymingCouplet(trait2)

  const intro = pick(intros).replace(/{name}/g, firstName)
  const outro = pick(outros).replace(/{name}/g, firstName)

  rap.value = `${intro}\n${line1a}\n${line1b}\n${line2a}\n${line2b}\n${outro}`
}

function speak() {
  if (!rap.value) return
  window.speechSynthesis.cancel()
  const utterance = new SpeechSynthesisUtterance(rap.value)
  utterance.rate = rate.value
  utterance.pitch = pitch.value
  if (singingVoices.value.length > 0) {
    utterance.voice = singingVoices.value[selectedVoice.value]
  }
  window.speechSynthesis.speak(utterance)
}
</script>
