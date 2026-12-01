namespace ant {
    class Ant {
        public:
            Ant();
            Ant(int lifeTime, int TimeBeforeDeath);
            virtual void move();
            virtual void returnToNest();

        private: 
            //Case[] memory;
            int lifeTime;
            int TimeBeforeDeath;
            //Case nest;
            
    };
};